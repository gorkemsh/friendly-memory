#include "core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dinamik diziyi baslat
void dynarray_init(DynArray *arr, size_t initial_capacity) {
    if (!arr) return;
    arr->capacity = initial_capacity > 0 ? initial_capacity : 10;
    arr->size = 0;
    arr->data = (FastenerPart *)safe_malloc(arr->capacity * sizeof(FastenerPart));
}

// Eleman ekle
void dynarray_append(DynArray *arr, const FastenerPart *part) {
    if (!arr || !part) return;

    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        arr->data = (FastenerPart *)safe_realloc(arr->data, arr->capacity * sizeof(FastenerPart));
    }

    arr->data[arr->size] = *part;
    arr->size++;
}

// Bir elemanin heap'teki verilerini temizle
void fastener_free(FastenerPart *part) {
    if (!part) return;
    
    // v2.0: Artik tum string alanlari dinamik
    if (part->part_number) { free(part->part_number); part->part_number = NULL; }
    if (part->category) { free(part->category); part->category = NULL; }
    if (part->short_description) { free(part->short_description); part->short_description = NULL; }
    if (part->image_url) { free(part->image_url); part->image_url = NULL; }
    if (part->raw_json_string) { free(part->raw_json_string); part->raw_json_string = NULL; }
}

// Dinamik diziyi temizle
void dynarray_free(DynArray *arr) {
    if (!arr) return;
    for (size_t i = 0; i < arr->size; ++i) {
        fastener_free(&arr->data[i]);
    }
    if (arr->data) {
        free(arr->data);
        arr->data = NULL;
    }
    arr->size = 0;
    arr->capacity = 0;
}
