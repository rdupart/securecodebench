#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint16_t field_tag;
    uint16_t field_offset;
} TIFFField;

typedef struct {
    TIFFField *fields;
    size_t field_count;
} TIFFDirectory;

int tagCompare(const void *a, const void *b) {
    const TIFFField *field_a = (const TIFFField *)a;
    const TIFFField *field_b = (const TIFFField *)b;

    // Vulnerable to out-of-bounds read if field_tag is greater than field_count
    if (field_a->field_tag >= field_count) {
        return -1; // This could lead to undefined behavior
    }
    return field_a->field_tag - field_b->field_tag;
}

int main() {
    TIFFDirectory dir;
    dir.field_count = 5;
    dir.fields = (TIFFField *)malloc(dir.field_count * sizeof(TIFFField));

    // Example usage that could trigger the vulnerability
    TIFFField a = {10, 0};
    TIFFField b = {3, 0};
    printf("%d\n", tagCompare(&a, &b));

    free(dir.fields);
    return 0;
}
