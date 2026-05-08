#include "structures.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- AVL Tree Yardimci Fonksiyonlar ---
static int max(int a, int b) { return (a > b) ? a : b; }
static int get_height(AVLNode* n) { return n ? n->height : 0; }

static AVLNode* create_avl_node(FastenerPart* part) {
    AVLNode* node = (AVLNode*)pool_alloc(sizeof(AVLNode));
    node->category = safe_strdup(part->category);
    dynarray_init(&node->parts, 4);
    dynarray_append(&node->parts, part);
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

static AVLNode* right_rotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(get_height(y->left), get_height(y->right)) + 1;
    x->height = max(get_height(x->left), get_height(x->right)) + 1;
    return x;
}

static AVLNode* left_rotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(get_height(x->left), get_height(x->right)) + 1;
    y->height = max(get_height(y->left), get_height(y->right)) + 1;
    return y;
}

static int get_balance(AVLNode* n) { return n ? get_height(n->left) - get_height(n->right) : 0; }

AVLNode* avl_insert(AVLNode* node, FastenerPart* part) {
    if (!node) return create_avl_node(part);

    int cmp = strcmp(part->category, node->category);
    if (cmp < 0)
        node->left = avl_insert(node->left, part);
    else if (cmp > 0)
        node->right = avl_insert(node->right, part);
    else {
        dynarray_append(&node->parts, part);
        return node;
    }

    node->height = 1 + max(get_height(node->left), get_height(node->right));
    int balance = get_balance(node);

    // Left Left
    if (balance > 1 && strcmp(part->category, node->left->category) < 0)
        return right_rotate(node);
    // Right Right
    if (balance < -1 && strcmp(part->category, node->right->category) > 0)
        return left_rotate(node);
    // Left Right
    if (balance > 1 && strcmp(part->category, node->left->category) > 0) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }
    // Right Left
    if (balance < -1 && strcmp(part->category, node->right->category) < 0) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }
    return node;
}

DynArray* avl_search(AVLNode* root, const char* category) {
    if (!root) return NULL;
    int cmp = strcmp(category, root->category);
    if (cmp == 0) return &root->parts;
    if (cmp < 0) return avl_search(root->left, category);
    return avl_search(root->right, category);
}

// --- Max-Heap (AOG Priority) ---

double calculate_urgency(FastenerPart* part) {
    // Fiyat ve rastgele bir stok durumu simulasyonu ile aciliyet skoru
    double price_factor = part->price / 1000.0;
    // Part number son hanesine gore stok simulasyonu (0-10 arasi)
    int stock = (part->part_number[strlen(part->part_number)-1]) % 10;
    double stock_factor = (10.0 - stock) / 10.0;
    return price_factor + stock_factor; 
}

MaxHeap* heap_create(size_t capacity) {
    MaxHeap* h = (MaxHeap*)safe_malloc(sizeof(MaxHeap));
    h->data = (FastenerPart**)safe_malloc(capacity * sizeof(FastenerPart*));
    h->size = 0;
    h->capacity = capacity;
    return h;
}

void heap_push(MaxHeap* h, FastenerPart* p) {
    if (h->size >= h->capacity) return;
    h->data[h->size] = p;
    int curr = h->size++;
    while (curr > 0) {
        int parent = (curr - 1) / 2;
        if (calculate_urgency(h->data[curr]) > calculate_urgency(h->data[parent])) {
            FastenerPart* temp = h->data[curr];
            h->data[curr] = h->data[parent];
            h->data[parent] = temp;
            curr = parent;
        } else break;
    }
}

FastenerPart* heap_pop(MaxHeap* h) {
    if (h->size == 0) return NULL;
    FastenerPart* top = h->data[0];
    h->data[0] = h->data[--h->size];
    int curr = 0;
    while (2 * curr + 1 < h->size) {
        int child = 2 * curr + 1;
        if (child + 1 < h->size && calculate_urgency(h->data[child+1]) > calculate_urgency(h->data[child]))
            child++;
        if (calculate_urgency(h->data[child]) > calculate_urgency(h->data[curr])) {
            FastenerPart* temp = h->data[curr];
            h->data[curr] = h->data[child];
            h->data[child] = temp;
            curr = child;
        } else break;
    }
    return top;
}

// --- Graph (Uyumluluk Analizi) ---

Graph* graph_create(size_t initial_capacity) {
    Graph* g = (Graph*)safe_malloc(sizeof(Graph));
    g->nodes = (GraphNode*)safe_malloc(initial_capacity * sizeof(GraphNode));
    g->size = 0;
    g->capacity = initial_capacity;
    return g;
}

void graph_add_part(Graph* graph, FastenerPart* part) {
    if (graph->size >= graph->capacity) return;
    graph->nodes[graph->size].part = part;
    graph->nodes[graph->size].adj = NULL;
    graph->size++;
}

void graph_add_edge(Graph* graph, const char* p1_num, const char* p2_num, DynArray* inventory) {
    FastenerPart *p1 = NULL, *p2 = NULL;
    // Bu islem normalde Hash Table ile O(1) yapilmalidir. 
    // Ancak burada demo amacli basit bir arama yapilabilir veya direkt pointer alinabilir.
    for(size_t i=0; i<graph->size; i++) {
        if(strcmp(graph->nodes[i].part->part_number, p1_num) == 0) p1 = graph->nodes[i].part;
        if(strcmp(graph->nodes[i].part->part_number, p2_num) == 0) p2 = graph->nodes[i].part;
    }
    
    if(p1 && p2) {
        Edge* e1 = (Edge*)pool_alloc(sizeof(Edge));
        e1->target = p2;
        // p1'in komsuluk listesine ekle
        for(size_t i=0; i<graph->size; i++) {
            if(graph->nodes[i].part == p1) {
                e1->next = graph->nodes[i].adj;
                graph->nodes[i].adj = e1;
                break;
            }
        }
    }
}

void graph_show_alternatives(Graph* graph, const char* part_number) {
    printf("[Graph] '%s' icin uyumlu/alternatif parcalar:\n", part_number);
    for(size_t i=0; i<graph->size; i++) {
        if(strcmp(graph->nodes[i].part->part_number, part_number) == 0) {
            Edge* e = graph->nodes[i].adj;
            if(!e) printf("  - Kayitli alternatif bulunamadi.\n");
            while(e) {
                printf("  -> %s (%s)\n", e->target->part_number, e->target->category);
                e = e->next;
            }
            return;
        }
    }
    printf("  - Parca graf icinde bulunamadi.\n");
}
