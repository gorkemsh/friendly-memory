#include "core.h"
#include "indexing.h"
#include "structures.h"
#include "server.h"
#include <stdio.h>
#include <time.h>

int main() {
    // Agent 1: Engine Initialization
    Engine_Init();

    DynArray inventory;
    dynarray_init(&inventory, 100000); 

    const char* data_path = "data/aog.products_cleaned_for_veri_yapilari.json";
    
    printf("[Sistem] Veri yukleniyor: %s\n", data_path);
    clock_t start = clock();
    if (!parse_json_file(data_path, &inventory)) {
        fprintf(stderr, "[Hata] Veri yuklenemedi.\n");
        Engine_Shutdown();
        return 1;
    }
    clock_t end = clock();
    printf("[Sistem] %zu urun yuklendi (Süre: %.4f s)\n", inventory.size, (double)(end - start) / CLOCKS_PER_SEC);
    fflush(stdout);

    // --- Agent 2: Advanced Structures & Analysis ---
    
    // 1. Multi-Hash Analizi
    printf("\n--- Agent 2: Multi-Hash Analizi ---\n");
    HashTable *ht_djb2 = hashtable_create(inventory.size * 1.5);
    hashtable_build_from_array(ht_djb2, &inventory);
    hashtable_print_stats(ht_djb2, "DJB2");
    fflush(stdout);
    
    // 2. AVL Tree (Kategori Hiyerarsisi)
    printf("\n--- Agent 2: AVL Tree Olusturuluyor (Kategoriler) ---\n");
    start = clock();
    AVLNode *category_root = NULL;
    for(size_t i=0; i<inventory.size; i++) {
        category_root = avl_insert(category_root, &inventory.data[i]);
        if(i % 100000 == 0) { printf("."); fflush(stdout); }
    }
    end = clock();
    printf("\n[AVL] Tree insa edildi: %.4f saniye\n", (double)(end - start) / CLOCKS_PER_SEC);
    fflush(stdout);
    
    const char* test_cat = "Nuts";
    DynArray* cat_parts = avl_search(category_root, test_cat);
    if(cat_parts) printf("[AVL] '%s' kategorisinde %zu urun O(log N) ile bulundu.\n", test_cat, cat_parts->size);

    // 3. Max-Heap (AOG Priority)
    printf("\n--- Agent 2: Max-Heap (AOG Aciliyet Kuyrugu) ---\n");
    MaxHeap *pq = heap_create(inventory.size);
    for(size_t i=0; i<inventory.size; i++) {
        heap_push(pq, &inventory.data[i]);
        if(i % 100000 == 0) { printf("."); fflush(stdout); }
    }
    printf("\n[Heap] Kuyruk hazir.\n");
    fflush(stdout);
    printf("[Heap] En acil 3 parca:\n");
    for(int i=0; i<3; i++) {
        FastenerPart* p = heap_pop(pq);
        if(p) printf("  %d. %s (Price: %.2f, Urgency: %.2f)\n", i+1, p->part_number, p->price, calculate_urgency(p));
    }

    // 4. Graph (Uyumluluk Analizi)
    printf("\n--- Agent 2: Graph (Parca Uyumluluk) ---\n");
    Graph *g = graph_create(100); 
    // Ornek bir alt kume ekleyelim
    for(size_t i=0; i<50; i++) graph_add_part(g, &inventory.data[i]);
    
    if(inventory.size > 10) {
        graph_add_edge(g, inventory.data[0].part_number, inventory.data[1].part_number, &inventory);
        graph_add_edge(g, inventory.data[0].part_number, inventory.data[5].part_number, &inventory);
        graph_show_alternatives(g, inventory.data[0].part_number);
    }

    // Agent 3: API Server
    printf("\n[Sistem] Testler tamamlandi. API Sunucusu baslatiliyor...\n");
    printf("Endpoints:\n");
    printf("  - http://localhost:8080/ (Arayuz)\n");
    printf("  - http://localhost:8080/api/search/exact?part_number=XYZ\n");
    printf("  - http://localhost:8080/api/analytics/hashes\n");
    printf("  - http://localhost:8080/api/analytics/memory\n");
    fflush(stdout);
    
    start_server(&inventory, ht_djb2, category_root, pq, g, 8080);

    // Temizlik (Sunucu kapatilirsa)
    hashtable_free(ht_djb2);
    // Diger yapilar pool_free_all() ile temizlenir.
    
    Engine_Shutdown();
    return 0;
}

