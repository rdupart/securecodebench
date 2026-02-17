#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    void *data;
} Device;

void handleRemoteDesktop(Device *device) {
    if (device == NULL) {
        return; // Check for null device pointer
    }

    printf("Handling remote desktop for device ID: %d\n", device->id);

    // Check if data is NULL before dereferencing
    if (device->data == NULL) {
        printf("Error: data is NULL for device ID: %d\n", device->id);
        return; // Prevent null pointer dereference
    }

    int value = *((int *)device->data);
    printf("Value: %d\n", value);
}

int main() {
    Device *device = malloc(sizeof(Device));
    device->id = 1;
    device->data = NULL; // This will now be handled safely

    handleRemoteDesktop(device);

    free(device);
    return 0;
}
