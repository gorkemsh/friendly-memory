#include "core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Guvenli Bellek Fonksiyonlari ---

void* safe_malloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr && size > 0) {
        fprintf(stderr, "[Hata] Kritik Bellek Tahsis Hatasi (%zu byte). Sistem kapatiliyor...\n", size);
        exit(1);
    }
    return ptr;
}

void* safe_realloc(void* ptr, size_t size) {
    void* new_ptr = realloc(ptr, size);
    if (!new_ptr && size > 0) {
        fprintf(stderr, "[Hata] Kritik Bellek Yeniden Tahsis Hatasi (%zu byte).\n", size);
        exit(1);
    }
    return new_ptr;
}

char* safe_strdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s);
    char* copy = (char*)safe_malloc(len + 1);
    strcpy(copy, s);
    return copy;
}

// --- Memory Pool (Arena Allocation) ---

typedef struct MemoryBlock {
    void* data;
    size_t used;
    size_t capacity;
    struct MemoryBlock* next;
} MemoryBlock;

static MemoryBlock* pool_head = NULL;
static const size_t BLOCK_SIZE = 1024 * 1024 * 32; // 32MB blocks

void* pool_alloc(size_t size) {
    // Hizalama (Alignment)
    size = (size + 7) & ~7;

    if (!pool_head || pool_head->used + size > pool_head->capacity) {
        size_t new_cap = (size > BLOCK_SIZE) ? size : BLOCK_SIZE;
        MemoryBlock* block = (MemoryBlock*)safe_malloc(sizeof(MemoryBlock));
        block->data = safe_malloc(new_cap);
        block->used = 0;
        block->capacity = new_cap;
        block->next = pool_head;
        pool_head = block;
    }

    void* ptr = (char*)pool_head->data + pool_head->used;
    pool_head->used += size;
    return ptr;
}

void pool_free_all() {
    MemoryBlock* curr = pool_head;
    while (curr) {
        MemoryBlock* next = curr->next;
        free(curr->data);
        free(curr);
        curr = next;
    }
    pool_head = NULL;
}

// --- Engine Kontrolu ---

void Engine_Init() {
    printf("[Sistem] Engine baslatiliyor (Bellek Havuzu aktif)...\n");
    // Gerekirse baska baslatma islemleri buraya
}

void Engine_Shutdown() {
    printf("[Sistem] Engine kapatiliyor. Bellek temizleniyor...\n");
    pool_free_all();
}
