#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} IOAccelerator;

void processAccelerator(IOAccelerator *accel) {
    if (accel->data == NULL) {
        // Dereferencing a NULL pointer leads to a crash or arbitrary code execution.
        printf("Data: %d\n", *(accel->data));
    } else {
        printf("Data: %d\n", *(accel->data));
    }
}

int main() {
    IOAccelerator *accel = malloc(sizeof(IOAccelerator));
    // Simulating a crafted app that does not initialize 'data'.
    accel->data = NULL; // Vulnerable state
    processAccelerator(accel);
    free(accel);
    return 0;
}
