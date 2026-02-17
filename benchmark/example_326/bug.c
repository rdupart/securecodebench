#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} HIDDevice;

void processDevice(HIDDevice *device) {
    // Vulnerability: dereferencing a NULL pointer if device is NULL
    int value = *(device->data);
    printf("Device data: %d\n", value);
}

int main() {
    HIDDevice *device = NULL; // Simulating a NULL pointer dereference
    processDevice(device); // This will cause a crash
    return 0;
}
