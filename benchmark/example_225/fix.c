#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    int arraybound;
} ArrayStruct;

void UnpackCore(ArrayStruct *pIe) {
    int countOffset = 0;

    for (int i = 0; i < 10; i++) {
        if (countOffset < pIe->arraybound - 1) { // Boundary check added
            pIe->data[countOffset] = i;
            countOffset++;
        } else {
            break; // Exit if we reach the boundary
        }
    }
}

int main() {
    ArrayStruct arr;
    arr.arraybound = 10; // Set the boundary
    arr.data = (int *)malloc(arr.arraybound * sizeof(int));

    UnpackCore(&arr);

    free(arr.data);
    return 0;
}
