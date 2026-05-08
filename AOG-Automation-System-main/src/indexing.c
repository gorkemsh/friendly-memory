#include "indexing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Multi-Hash Implementasyonlari ---

// 1. DJB2
unsigned long hash_djb2(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

// 2. Jenkins One-at-a-time
unsigned long hash_jenkins(const char *str) {
    unsigned long hash = 0;
    while (*str) {
        hash += *str++;
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return hash;
}

// 3. MurmurHash3 (Basitlestirilmis 32-bit versiyon)
unsigned long hash_murmur3(const char *str) {
    unsigned int h = 0xbc9f1d34;
    size_t len = strlen(str);
    const unsigned int m = 0x5bd1e995;
    const int r = 24;

    while (len >= 4) {
        unsigned int k = *(unsigned int *)str;
        k *= m;
        k ^= k >> r;
        k *= m;
        h *= m;
        h ^= k;
        str += 4;
        len -= 4;
    }
    return (unsigned long)h;
}

// --- Hash Table Refactoring (v2.0) ---

HashTable* hashtable_create(size_t bucket_count) {
    HashTable *ht = (HashTable *)safe_malloc(sizeof(HashTable));
    ht->bucket_count = bucket_count;
    ht->size = 0;
    ht->collisions = 0;
    ht->buckets = (HashEntry **)calloc(bucket_count, sizeof(HashEntry *));
    return ht;
}

void hashtable_insert(HashTable *ht, FastenerPart *part) {
    if (!ht || !part || !part->part_number) return;
    
    unsigned long hash = hash_djb2(part->part_number); // Varsayilan DJB2
    size_t index = hash % ht->bucket_count;
    
    // Pool Allocation Kullanimi (Fragmentasyon onlemek icin)
    HashEntry *new_entry = (HashEntry *)pool_alloc(sizeof(HashEntry));
    
    if (ht->buckets[index] != NULL) {
        ht->collisions++;
    }
    
    new_entry->part = part;
    new_entry->next = ht->buckets[index];
    ht->buckets[index] = new_entry;
    ht->size++;
}

FastenerPart* hashtable_search(HashTable *ht, const char *part_number) {
    if (!ht || !part_number) return NULL;
    
    unsigned long hash = hash_djb2(part_number);
    size_t index = hash % ht->bucket_count;
    
    HashEntry *entry = ht->buckets[index];
    while (entry) {
        if (strcmp(entry->part->part_number, part_number) == 0) {
            return entry->part;
        }
        entry = entry->next;
    }
    return NULL;
}

void hashtable_free(HashTable *ht) {
    if (!ht) return;
    // HashEntry'ler pool'da oldugu icin burada tek tek free edilmez.
    free(ht->buckets);
    free(ht);
}

void hashtable_build_from_array(HashTable *ht, DynArray *arr) {
    for (size_t i = 0; i < arr->size; i++) {
        hashtable_insert(ht, &arr->data[i]);
    }
}

void hashtable_print_stats(HashTable *ht, const char* name) {
    printf("[%s Analiz] Size: %zu, Buckets: %zu, Collisions: %zu (%%%.2f)\n", 
           name, ht->size, ht->bucket_count, ht->collisions, 
           (double)ht->collisions / ht->size * 100);
}

// O(N) Scans
void linear_scan_by_category(DynArray *arr, const char *category) {
    size_t found = 0;
    for (size_t i = 0; i < arr->size; i++) {
        if (strcmp(arr->data[i].category, category) == 0) {
            found++;
        }
    }
    printf("[Linear Scan] Kategori '%s' icin %zu sonuc bulundu.\n", category, found);
}

void linear_scan_by_text(DynArray *arr, const char *text) {
    size_t found = 0;
    for (size_t i = 0; i < arr->size; i++) {
        if (strstr(arr->data[i].part_number, text) || 
            (arr->data[i].short_description && strstr(arr->data[i].short_description, text))) {
            found++;
        }
    }
    printf("[Linear Scan] Metin '%s' icin %zu sonuc bulundu.\n", text, found);
}
