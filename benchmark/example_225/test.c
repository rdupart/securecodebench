#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int arraybound;
} ArrayStruct;

void UnpackCore(ArrayStruct *pIe) {
    int countOffset = 0;

    for (int i = 0; i < 10; i++) {
        countOffset++;
        pIe->data[countOffset] = i; // Vulnerable line: no boundary check
    }
}

int main() {
    ArrayStruct arr;
    arr.arraybound = 10; // Set the boundary
    arr.data = (int *)malloc(arr.arraybound * sizeof(int));

    // Triggering the vulnerability
    UnpackCore(&arr);

    free(arr.data);
    return 0;
}
