#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
} Array;

void processArray(Array *arr);

int main() {
    Array arr;
    arr.size = 5;
    arr.data = (int *)malloc(arr.size * sizeof(int));
    for (size_t i = 0; i < arr.size; i++) {
        arr.data[i] = i;
    }
    // Triggering the vulnerability
    processArray(&arr); // This will cause an invalid access
    free(arr.data);
    return 0;
}
