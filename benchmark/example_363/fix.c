#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint16_t field_tag;
    uint16_t field_offset;
} TIFFField;

typedef struct {
    TIFFField *fields;
    size_t field_count;
} TIFFDirectory;

int tagCompare(const void *a, const void *b, size_t field_count) {
    const TIFFField *field_a = (const TIFFField *)a;
    const TIFFField *field_b = (const TIFFField *)b;

    // Check bounds before accessing field_tag
    if (field_a->field_tag >= field_count || field_b->field_tag >= field_count) {
        return -1; // Prevent out-of-bounds access
    }
    return field_a->field_tag - field_b->field_tag;
}

int main() {
    TIFFDirectory dir;
    dir.field_count = 5;
    dir.fields = (TIFFField *)malloc(dir.field_count * sizeof(TIFFField));

    TIFFField a = {4, 0}; // Valid tag
    TIFFField b = {3, 0}; // Valid tag
    printf("%d\n", tagCompare(&a, &b, dir.field_count));

    free(dir.fields);
    return 0;
}
