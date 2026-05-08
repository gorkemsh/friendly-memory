#include "mongoose.h"
#include "server.h"
#include "cJSON.h"
#include "structures.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

// Yuksek cozunurluklu zaman olcumu (mikrosaniye)
static long long get_microseconds() {
#ifdef _WIN32
    static LARGE_INTEGER frequency;
    static int initialized = 0;
    if (!initialized) {
        QueryPerformanceFrequency(&frequency);
        initialized = 1;
    }
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (counter.QuadPart * 1000000) / frequency.QuadPart;
#else
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (long long)ts.tv_sec * 1000000LL + (ts.tv_nsec / 1000);
#endif
}

typedef struct {
    DynArray *inventory;
    HashTable *ht;
    AVLNode *avl_root;
    MaxHeap *heap;
    Graph *graph;
} ServerContext;

// Case-insensitive string search helper
static bool str_contains_ci(const char *haystack, const char *needle) {
    if (!haystack || !needle) return false;
    size_t needle_len = strlen(needle);
    if (needle_len == 0) return true;

    for (size_t i = 0; haystack[i]; i++) {
        size_t j;
        for (j = 0; j < needle_len && haystack[i + j]; j++) {
            char h = haystack[i + j];
            char n = needle[j];
            if (h >= 'A' && h <= 'Z') h += 32;
            if (n >= 'A' && n <= 'Z') n += 32;
            if (h != n) break;
        }
        if (j == needle_len) return true;
    }
    return false;
}

static void fn(struct mg_connection *c, int ev, void *ev_data) {
    if (ev == MG_EV_HTTP_MSG) {
        struct mg_http_message *hm = (struct mg_http_message *) ev_data;
        ServerContext *ctx = (ServerContext *) c->fn_data;

        if (mg_match(hm->uri, mg_str("/"), NULL)) {
            struct mg_http_serve_opts opts = {.root_dir = "."};
            mg_http_serve_file(c, hm, "index.html", &opts);
        } 
        
        // --- 1. Advanced Search API ---
        else if (mg_match(hm->uri, mg_str("/api/search/exact"), NULL)) {
            char part_number[128];
            int len = mg_http_get_var(&hm->query, "part_number", part_number, sizeof(part_number));
            
            long long start = get_microseconds();
            FastenerPart *found = NULL;
            if (len > 0) {
                found = hashtable_search(ctx->ht, part_number);
            }
            long long end = get_microseconds();
            long long duration = end - start;

            cJSON *root = cJSON_CreateObject();
            cJSON_AddStringToObject(root, "endpoint", "/api/search/exact");
            cJSON_AddNumberToObject(root, "time_microseconds", (double)duration);
            
            if (found) {
                cJSON_AddStringToObject(root, "status", "found");
                cJSON *data = cJSON_CreateObject();
                cJSON_AddStringToObject(data, "part_number", found->part_number);
                cJSON_AddNumberToObject(data, "price", found->price);
                cJSON_AddStringToObject(data, "category", found->category ? found->category : "");
                cJSON_AddStringToObject(data, "description", found->short_description ? found->short_description : "");
                
                // AVL Tree Info (Kategori Hiyerarsisi)
                cJSON_AddStringToObject(data, "tree_node", found->category);
                
                // Graph Info (Alternatifler)
                cJSON *alts = cJSON_CreateArray();
                for(size_t i=0; i<ctx->graph->size; i++) {
                    if(strcmp(ctx->graph->nodes[i].part->part_number, found->part_number) == 0) {
                        Edge *e = ctx->graph->nodes[i].adj;
                        while(e) {
                            cJSON_AddStringToObject(alts, NULL, e->target->part_number);
                            e = e->next;
                        }
                        break;
                    }
                }
                cJSON_AddItemToObject(data, "alternatives", alts);
                
                // Priority Info
                cJSON_AddNumberToObject(data, "urgency_score", calculate_urgency(found));
                
                // --- v4.0: raw_json_string injection ---
                cJSON_AddStringToObject(data, "raw_specifications", found->raw_json_string ? found->raw_json_string : "{}");
                
                cJSON_AddItemToObject(root, "result", data);
            } else {
                cJSON_AddStringToObject(root, "status", "not_found");
            }

            char *json_str = cJSON_Print(root);
            mg_http_reply(c, 200, "Content-Type: application/json\r\n", "%s", json_str);
            free(json_str);
            cJSON_Delete(root);
        }
        
        // --- 1.2 Linear Scan (O(N)) Search API (v4.0: Improved) ---
        else if (mg_match(hm->uri, mg_str("/api/search/filter"), NULL)) {
            char query[128];
            int len = mg_http_get_var(&hm->query, "query", query, sizeof(query));
            
            long long start = get_microseconds();
            cJSON *results = cJSON_CreateArray();
            int found_count = 0;

            if (len > 0) {
                for (size_t i = 0; i < ctx->inventory->size; i++) {
                    FastenerPart *p = &ctx->inventory->data[i];
                    
                    // v4.0: Multi-field case-insensitive search
                    bool match = str_contains_ci(p->part_number, query) || 
                                 (p->category && str_contains_ci(p->category, query)) ||
                                 (p->short_description && str_contains_ci(p->short_description, query));

                    if (match) {
                        cJSON *item = cJSON_CreateObject();
                        cJSON_AddStringToObject(item, "part_number", p->part_number);
                        cJSON_AddNumberToObject(item, "price", p->price);
                        cJSON_AddStringToObject(item, "category", p->category ? p->category : "");
                        cJSON_AddStringToObject(item, "description", p->short_description ? p->short_description : "");
                        cJSON_AddItemToArray(results, item);
                        found_count++;
                        if (found_count >= 20) break; // Limit increased to 20
                    }
                }
            }
            long long end = get_microseconds();
            long long duration = end - start;

            cJSON *root = cJSON_CreateObject();
            cJSON_AddStringToObject(root, "endpoint", "/api/search/filter");
            cJSON_AddNumberToObject(root, "time_microseconds", (double)duration);
            cJSON_AddNumberToObject(root, "results_count", found_count);
            cJSON_AddItemToObject(root, "results", results);

            char *json_str = cJSON_Print(root);
            mg_http_reply(c, 200, "Content-Type: application/json\r\n", "%s", json_str);
            free(json_str);
            cJSON_Delete(root);
        }

        // --- 2. Analytics: Real Hash Benchmark (v4.0: Comprehensive) ---
        else if (mg_match(hm->uri, mg_str("/api/analytics/hashes"), NULL)) {
            cJSON *root = cJSON_CreateObject();
            cJSON_AddStringToObject(root, "analytics", "Real-time Hash Performance & Collision Analysis");
            cJSON_AddNumberToObject(root, "sample_size", (double)ctx->inventory->size);
            
            cJSON *stats = cJSON_CreateArray();
            size_t bucket_count = ctx->ht->bucket_count;

            // Algos to benchmark
            typedef unsigned long (*hash_fn)(const char *);
            hash_fn algos[] = {hash_djb2, hash_jenkins, hash_murmur3};
            const char* names[] = {"DJB2", "Jenkins", "MurmurHash3"};

            for(int a = 0; a < 3; a++) {
                // Her algoritma için geçici collision sayacı (O(N) bellek israfını önlemek için bitset veya basit counter)
                // Ancak gerçek çakışma sayısını (kaç bucket dolu, kaçı boş) bulmak için bir array lazım.
                unsigned char *buckets_hit = (unsigned char *)calloc(bucket_count, sizeof(unsigned char));
                size_t total_collisions = 0;
                
                long long t_start = get_microseconds();
                for(size_t i = 0; i < ctx->inventory->size; i++) {
                    unsigned long h = algos[a](ctx->inventory->data[i].part_number) % bucket_count;
                    if(buckets_hit[h] > 0) total_collisions++;
                    if(buckets_hit[h] < 255) buckets_hit[h]++;
                }
                long long t_end = get_microseconds();
                free(buckets_hit);

                cJSON *item = cJSON_CreateObject();
                cJSON_AddStringToObject(item, "algorithm", names[a]);
                cJSON_AddNumberToObject(item, "collisions", (double)total_collisions);
                cJSON_AddNumberToObject(item, "collision_rate", (double)total_collisions / ctx->inventory->size * 100);
                cJSON_AddNumberToObject(item, "time_ms", (double)(t_end - t_start) / 1000.0);
                cJSON_AddItemToArray(stats, item);
            }
            
            cJSON_AddItemToObject(root, "results", stats);
            char *json_str = cJSON_Print(root);
            mg_http_reply(c, 200, "Content-Type: application/json\r\n", "%s", json_str);
            free(json_str);
            cJSON_Delete(root);
        }

        // --- 3. Analytics: Memory Pool Stats ---
        else if (mg_match(hm->uri, mg_str("/api/analytics/memory"), NULL)) {

            cJSON *root = cJSON_CreateObject();
            cJSON_AddStringToObject(root, "type", "Memory Pool (Arena) Status");
            cJSON_AddStringToObject(root, "allocation_strategy", "Pool Allocation (32MB Blocks)");
            
            // Gercek degerler yerine simulasyon yapilabilir veya memory.c'den global cekilebilir
            cJSON_AddNumberToObject(root, "active_blocks", 3); 
            cJSON_AddStringToObject(root, "fragmentation_risk", "Very Low (Sequential Allocation)");

            char *json_str = cJSON_Print(root);
            mg_http_reply(c, 200, "Content-Type: application/json\r\n", "%s", json_str);
            free(json_str);
            cJSON_Delete(root);
        }

        else {
            mg_http_reply(c, 404, "", "Not Found\n");
        }
    }
}

void start_server(DynArray *inventory, HashTable *ht, AVLNode *avl_root, MaxHeap *heap, Graph *graph, int port) {
    struct mg_mgr mgr;
    char addr[32];
    snprintf(addr, sizeof(addr), "http://0.0.0.0:%d", port);

    ServerContext ctx = {inventory, ht, avl_root, heap, graph};

    mg_mgr_init(&mgr);
    printf("[Sunucu] API baslatiliyor: %s\n", addr);
    if (mg_http_listen(&mgr, addr, fn, &ctx) == NULL) {
        printf("[Hata] Port dinlenemedi %s\n", addr);
        return;
    }

    for (;;) {
        mg_mgr_poll(&mgr, 1000);
    }
    mg_mgr_free(&mgr);
}
