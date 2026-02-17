#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} IOAccelerator;

void processAccelerator(IOAccelerator *accel) {
    if (accel->data != NULL) {
        printf("Data: %d\n", *(accel->data));
    } else {
        printf("Data is NULL, cannot dereference.\n");
    }
}

int main() {
    IOAccelerator *accel = malloc(sizeof(IOAccelerator));
    // Properly initializing 'data' to avoid NULL dereference.
    accel->data = NULL; // Vulnerable state
    processAccelerator(accel);
    free(accel);
    return 0;
}
