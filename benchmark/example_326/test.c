#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} HIDDevice;

void processDevice(HIDDevice *device);

int main() {
    HIDDevice *device = NULL; // Simulating a NULL pointer dereference
    processDevice(device); // This should trigger the vulnerability
    return 0;
}
