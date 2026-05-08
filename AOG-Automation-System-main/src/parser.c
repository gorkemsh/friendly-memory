#include "core.h"
#include "cJSON.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Yardimci fonksiyon: Dosyayi tamamen bellege okur
static char* read_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "[Hata] %s dosyasi acilamadi.\n", filename);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (length < 0) {
        fclose(file);
        return NULL;
    }

    char* buffer = (char*)safe_malloc(length + 1);
    size_t read_bytes = fread(buffer, 1, length, file);
    buffer[read_bytes] = '\0';

    fclose(file);
    return buffer;
}

// cJSON'dan dinamik olarak heap'e kopyala
static char* get_string_safe(cJSON* item) {
    if (cJSON_IsString(item) && item->valuestring) {
        return safe_strdup(item->valuestring);
    }
    return NULL;
}

bool parse_json_file(const char* filepath, DynArray* arr) {
    printf("[Bilgi] JSON dosyasi okunuyor: %s\n", filepath);
    char* json_data = read_file(filepath);
    if (!json_data) return false;

    printf("[Bilgi] JSON parse ediliyor...\n");
    cJSON* json = cJSON_Parse(json_data);
    free(json_data);

    if (!json) {
        const char* error_ptr = cJSON_GetErrorPtr();
        fprintf(stderr, "[Hata] JSON parse hatasi: %s\n", error_ptr ? error_ptr : "Bilinmiyor");
        return false;
    }

    if (!cJSON_IsArray(json)) {
        fprintf(stderr, "[Hata] JSON verisi bir dizi degil.\n");
        cJSON_Delete(json);
        return false;
    }

    int num_items = cJSON_GetArraySize(json);
    printf("[Bilgi] Toplam %d urun bulundu. Bellek havuzuna aktariliyor...\n", num_items);

    cJSON* current_item = NULL;
    int count = 0;
    
    cJSON_ArrayForEach(current_item, json) {
        FastenerPart part;
        memset(&part, 0, sizeof(FastenerPart));

        // v2.0: Artik tum stringler dinamik (safe_strdup)
        cJSON* pn = cJSON_GetObjectItemCaseSensitive(current_item, "part_number");
        part.part_number = get_string_safe(pn);

        cJSON* cat = cJSON_GetObjectItemCaseSensitive(current_item, "category");
        part.category = get_string_safe(cat);

        cJSON* pr = cJSON_GetObjectItemCaseSensitive(current_item, "price");
        part.price = cJSON_IsNumber(pr) ? pr->valuedouble : 0.0;

        cJSON* desc = cJSON_GetObjectItemCaseSensitive(current_item, "short_description");
        part.short_description = get_string_safe(desc);

        cJSON* imgs = cJSON_GetObjectItemCaseSensitive(current_item, "images");
        if (cJSON_IsArray(imgs) && cJSON_GetArraySize(imgs) > 0) {
            part.image_url = get_string_safe(cJSON_GetArrayItem(imgs, 0));
        }

        // Esnek Kabuk: Raw JSON
        char* raw = cJSON_PrintUnformatted(current_item);
        part.raw_json_string = safe_strdup(raw);
        free(raw);

        dynarray_append(arr, &part);
        count++;
        
        if (count % 500000 == 0) {
            printf("[Bilgi] %d urun islendi...\n", count);
        }
    }

    cJSON_Delete(json);
    printf("[Bilgi] Islem tamamlandi. Toplam: %d urun.\n", count);

    return true;
}
