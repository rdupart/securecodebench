#include <stdio.h>
#include <stdlib.h>

#define UMAX_ENTRY 1000 // Example maximum entry value

typedef struct {
    size_t numUnpackStreams;
} Format;

int read_SubStreamsInfo(Format *f, size_t numFormats);

int main() {
    // Test case that triggers the vulnerability
    Format f[2] = {{SIZE_MAX}, {SIZE_MAX}}; // This should trigger an overflow
    int result = read_SubStreamsInfo(f, 2);
    printf("Result: %d\n", result); // Expecting -1 due to overflow check
    return 0;
}
