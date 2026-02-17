#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define LONG_INPUT "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"

int main() {
    struct iowarrior dev;
    size_t result;

    // Simulate a write with a long input
    result = iowarrior_write(&dev, LONG_INPUT, strlen(LONG_INPUT));
    if (result < 0) {
        printf("Write failed with error: %ld\n", result);
    } else {
        printf("Write succeeded, bytes written: %zu\n", result);
    }

    return 0;
}
