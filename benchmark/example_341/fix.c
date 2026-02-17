#include <stdio.h>
#include <stdlib.h>

struct ring {
    size_t rx_buffersize;
    size_t frameoffset;
};

struct meta {
    unsigned long dmaaddr;
};

void dma_rx(struct ring *ring, struct meta *meta, size_t len) {
    unsigned long dmaaddr;

    dmaaddr = meta->dmaaddr;
    goto drop_recycle_buffer;

    if (unlikely(len + ring->frameoffset > ring->rx_buffersize)) {
        /* The data did not fit into one descriptor buffer
         * and is split over multiple buffers.
         * This should never happen, as we try to allocate buffers
         */
        printf("Buffer overflow risk!\n");
    }

drop_recycle_buffer:
    // Logic to recycle buffer
    return;
}
