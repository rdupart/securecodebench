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

int tagCompare(const void *a, const void *b, size_t field_count);

int main() {
    TIFFDirectory dir;
    dir.field_count = 5; // Set field count
    dir.fields = (TIFFField *)malloc(dir.field_count * sizeof(TIFFField));

    // Set up fields for testing
    for (size_t i = 0; i < dir.field_count; i++) {
        dir.fields[i].field_tag = i; // Valid tags
    }

    TIFFField invalid = {10, 0}; // Invalid tag
    printf("%d\n", tagCompare(&invalid, &dir.fields[0], dir.field_count)); // This should be safe now

    free(dir.fields);
    return 0;
}
