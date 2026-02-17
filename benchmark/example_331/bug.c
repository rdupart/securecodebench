#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
} Array;

void processArray(Array *arr) {
    if (arr == NULL || arr->data == NULL) {
        return;
    }
    for (size_t i = 0; i <= arr->size; i++) { // Off-by-one error
        printf("%d\n", arr->data[i]); // Potential invalid pointer dereference
    }
}

int main() {
    Array arr;
    arr.size = 5;
    arr.data = (int *)malloc(arr.size * sizeof(int));
    for (size_t i = 0; i < arr.size; i++) {
        arr.data[i] = i;
    }
    processArray(&arr);
    free(arr.data);
    return 0;
}
