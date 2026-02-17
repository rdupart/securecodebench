#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} IOAccelerator;

void processAccelerator(IOAccelerator *accel) {
    if (accel->data == NULL) {
        printf("Data: %d\n", *(accel->data)); // Vulnerable line
    }
}

int main() {
    IOAccelerator *accel = malloc(sizeof(IOAccelerator));
    accel->data = NULL; // Simulating a crafted app
    processAccelerator(accel); // This will trigger the vulnerability
    free(accel);
    return 0;
}
