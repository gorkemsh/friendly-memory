#ifndef CORE_H
#define CORE_H

#include <stddef.h>
#include <stdbool.h>

// --- Guvenli Bellek Yonetimi ---
void* safe_malloc(size_t size);
void* safe_realloc(void* ptr, size_t size);
char* safe_strdup(const char* s);

// --- Pool Allocation (Arena) ---
// Not: 1.6M urun icin devasa bloklar halinde bellek tahsis eder.
void* pool_alloc(size_t size);
void pool_free_all();

// --- Sert Cekirdek + Esnek Kabuk (v2.0: Tam Dinamik) ---
typedef struct {
    char* part_number;    // Artik dinamik (char*), bellek tasarrufu saglar.
    double price;         // Sert alan
    char* category;       // Artik dinamik (char*)
    
    // Esnek Kabuk (Heap)
    char* short_description; 
    char* image_url;         
    char* raw_json_string; 
} FastenerPart;

// Dinamik Dizi
typedef struct {
    FastenerPart* data;
    size_t size;
    size_t capacity;
} DynArray;

// --- Engine Kontrolu ---
void Engine_Init();
void Engine_Shutdown();

// --- Fonksiyonlar ---
void dynarray_init(DynArray* arr, size_t initial_capacity);
void dynarray_append(DynArray* arr, const FastenerPart* part);
void dynarray_free(DynArray* arr);
void fastener_free(FastenerPart* part);

// Parser
bool parse_json_file(const char* filepath, DynArray* arr);

#endif // CORE_H
