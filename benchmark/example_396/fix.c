#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define SICSLOWPAN_FRAGMENT_SIZE (127 - 2 - 15)
#define SICSLOWPAN_FRAGMENT_BUFFERS 4
#define UIP_IP_BUF ((uint8_t *)0x4000) // Dummy address for UIP buffer

typedef struct {
    uint8_t offset;
    uint8_t len;
    uint8_t index;
    uint8_t data[128]; // Example size
} fragment_buffer_t;

fragment_buffer_t frag_buf[SICSLOWPAN_FRAGMENT_BUFFERS];

int packetbuf_datalen() {
    return 100; // Dummy value
}

int packetbuf_hdr_len = 10;
uint8_t *packetbuf_ptr = (uint8_t *)0x5000; // Dummy address

int store_fragment(uint8_t index, uint8_t offset) {
    int i;
    int len = packetbuf_datalen() - packetbuf_hdr_len;

    if(len < 0 || len > SICSLOWPAN_FRAGMENT_SIZE) {
        return -1; // Unacceptable fragment size
    }

    for(i = 0; i < SICSLOWPAN_FRAGMENT_BUFFERS; i++) {
        if(frag_buf[i].len == 0) {
            frag_buf[i].offset = offset;
            frag_buf[i].len = len;
            frag_buf[i].index = index;
            memcpy(frag_buf[i].data, packetbuf_ptr + packetbuf_hdr_len, len);
            return len;
        }
    }
    return -1; // Failed
}
