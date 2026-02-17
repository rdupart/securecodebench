#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define UMAX_ENTRY 1000 // Example maximum entry value

typedef struct {
    size_t numUnpackStreams;
} Format;

int read_SubStreamsInfo(Format *f, size_t numFormats) {
    size_t unpack_streams = 0;

    for (size_t i = 0; i < numFormats; i++) {
        if (f[i].numUnpackStreams == 0) {
            return (-1);
        }
        if (UMAX_ENTRY < f[i].numUnpackStreams) {
            return (-1);
        }
        if (unpack_streams > SIZE_MAX - UMAX_ENTRY) {
            return (-1);
        }
        unpack_streams += (size_t)f[i].numUnpackStreams;
    }
    return 0; // Success
}

int main() {
    Format f[2] = {{500}, {600}}; // Example data
    int result = read_SubStreamsInfo(f, 2);
    printf("Result: %d\n", result);
    return 0;
}
