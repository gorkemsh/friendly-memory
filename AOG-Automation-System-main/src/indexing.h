#ifndef INDEXING_H
#define INDEXING_H

#include "core.h"

// Hash Table Entry (Memory Pool uyumlu)
typedef struct HashEntry {
    FastenerPart *part;
    struct HashEntry *next;
} HashEntry;

// Hash Table Structure (Analiz ozellikli)
typedef struct {
    HashEntry **buckets;
    size_t bucket_count;
    size_t size;
    size_t collisions; // Analiz icin
} HashTable;

// Multi-Hash Fonksiyonlari
unsigned long hash_djb2(const char *str);
unsigned long hash_jenkins(const char *str);
unsigned long hash_murmur3(const char *str);

// Hash Table Fonksiyonlari
HashTable* hashtable_create(size_t bucket_count);
void hashtable_insert(HashTable *ht, FastenerPart *part);
FastenerPart* hashtable_search(HashTable *ht, const char *part_number);
void hashtable_free(HashTable *ht);
void hashtable_build_from_array(HashTable *ht, DynArray *arr);

// Analiz Fonksiyonu
void hashtable_print_stats(HashTable *ht, const char* name);

// O(N) Linear Scan
void linear_scan_by_category(DynArray *arr, const char *category);
void linear_scan_by_text(DynArray *arr, const char *text);

#endif // INDEXING_H
