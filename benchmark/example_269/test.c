#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *buffer;
} AudioDevice;

AudioDevice* open_audio_device() {
    AudioDevice *device = malloc(sizeof(AudioDevice));
    device->buffer = malloc(1024); // Allocate buffer
    free(device->buffer); // Double free vulnerability
    free(device->buffer); // This will cause a use-after-free
    return device;
}

int main() {
    AudioDevice *device = open_audio_device();
    // Attempt to access device->buffer here would lead to undefined behavior
    return 0;
}
