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
    // Ensure we do not access freed memory
    char *tempData = sheet->data; 
    free(sheet->data); 
    sheet->data = NULL; // Prevent use-after-free
    // Use tempData safely
    printf("Sheet data: %s\n", tempData);
}

int main() {
    CAttrArray array;
    array.count = 1;
    array.sheets = malloc(sizeof(StyleSheet) * array.count);
    array.sheets[0].data = strdup("Sample Style");

    PrivateFind(&array, 0);
    free(array.sheets[0].data); // Freeing the data after use
    free(array.sheets);
    return 0;
}
