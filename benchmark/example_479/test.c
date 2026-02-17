#include <stdio.h>
#include <stdint.h>

#define NE2000_IOPORT_BASE 0x300
#define NE2000_BUFFER_SIZE 256

uint8_t ne2000_buffer[NE2000_BUFFER_SIZE];

void ne2000_ioport_write(uint16_t port, uint8_t value) {
    if (port < NE2000_IOPORT_BASE || port >= NE2000_IOPORT_BASE + NE2000_BUFFER_SIZE) {
        printf("Out of bounds write attempt at port: %x\n", port);
        return;
    }
    ne2000_buffer[port - NE2000_IOPORT_BASE] = value; // Potential OOB write
}

int main() {
    // Triggering out-of-bounds write
    ne2000_ioport_write(0x400, 0xFF); // This should trigger the out-of-bounds check
    return 0;
}
