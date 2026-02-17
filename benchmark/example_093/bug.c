#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} StyleSheet;

typedef struct {
    StyleSheet *sheets;
    size_t count;
} CAttrArray;

void PrivateFind(CAttrArray *array, size_t index) {
    if (index >= array->count) return;

    StyleSheet *sheet = &array->sheets[index];
    free(sheet->data); // Use-after-free vulnerability
    // Assume some other operation that uses sheet->data after it has been freed
    printf("Sheet data: %s\n", sheet->data); // Accessing freed memory
}

int main() {
    CAttrArray array;
    array.count = 1;
    array.sheets = malloc(sizeof(StyleSheet) * array.count);
    array.sheets[0].data = strdup("Sample Style");

    PrivateFind(&array, 0);
    free(array.sheets);
    return 0;
}
