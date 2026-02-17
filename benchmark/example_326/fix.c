#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} HIDDevice;

void processDevice(HIDDevice *device) {
    // Check for NULL pointer before dereferencing
    if (device == NULL || device->data == NULL) {
        fprintf(stderr, "Error: Invalid device or data\n");
        return;
    }
    int value = *(device->data);
    printf("Device data: %d\n", value);
}

int main() {
    HIDDevice *device = NULL; // Simulating a NULL pointer
    processDevice(device); // Safely handled
    return 0;
}
