#include <stdio.h>
#include <stdint.h>

int fmt_okt_load_song(uint32_t plen) {
    if (plen > 0xFFFF) {
        // Integer underflow occurs here if plen is large
        uint32_t size = 0x10000 - plen; // This can cause an underflow
        uint8_t *buffer = malloc(size);
        if (!buffer) {
            return -1; // Allocation failed
        }
        // Process the buffer...
        free(buffer);
    }
    return 0;
}

int main() {
    uint32_t plen = 0x10000; // Example of a large plen
    fmt_okt_load_song(plen);
    return 0;
}
