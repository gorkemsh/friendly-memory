#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "core.h"

// --- AVL Tree (Kategori Hiyerarsisi) ---
typedef struct AVLNode {
    char *category;
    DynArray parts; 
    struct AVLNode *left, *right;
    int height;
} AVLNode;

AVLNode* avl_insert(AVLNode* node, FastenerPart* part);
DynArray* avl_search(AVLNode* root, const char* category);
void avl_free(AVLNode* node); // Pool kullanilmazsa gerekebilir

// --- Max-Heap (AOG Priority Queue) ---
typedef struct {
    FastenerPart **data;
    size_t size;
    size_t capacity;
} MaxHeap;

MaxHeap* heap_create(size_t capacity);
void heap_push(MaxHeap* heap, FastenerPart* part);
FastenerPart* heap_pop(MaxHeap* heap);
double calculate_urgency(FastenerPart* part);

// --- Graph (Uyumluluk Analizi) ---
// Not: Basitlik icin komsuluk listesi kullanilmistir.
typedef struct Edge {
    FastenerPart *target;
    struct Edge *next;
} Edge;

typedef struct {
    FastenerPart *part;
    Edge *adj;
} GraphNode;

typedef struct {
    GraphNode *nodes;
    size_t size;
    size_t capacity;
} Graph;

Graph* graph_create(size_t initial_capacity);
void graph_add_part(Graph* graph, FastenerPart* part);
void graph_add_edge(Graph* graph, const char* p1_num, const char* p2_num, DynArray* inventory);
void graph_show_alternatives(Graph* graph, const char* part_number);

#endif
