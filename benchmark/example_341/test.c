#include <stdio.h>
#include <stdlib.h>

struct ring {
    size_t rx_buffersize;
    size_t frameoffset;
};

struct meta {
    unsigned long dmaaddr;
};

void dma_rx(struct ring *ring, struct meta *meta, size_t len);

int main() {
    struct ring test_ring = { .rx_buffersize = 100, .frameoffset = 10 };
    struct meta test_meta = { .dmaaddr = 0x12345678 };

    // This should trigger the vulnerability
    dma_rx(&test_ring, &test_meta, 95); // 95 + 10 > 100

    return 0;
}
