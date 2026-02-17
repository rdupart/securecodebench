#include <stdio.h>
#include <stdint.h>
#include <string.h>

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

void ne2000_ioport_read(uint16_t port) {
    if (port < NE2000_IOPORT_BASE || port >= NE2000_IOPORT_BASE + NE2000_BUFFER_SIZE) {
        printf("Out of bounds read attempt at port: %x\n", port);
        return;
    }
    printf("Read value: %x\n", ne2000_buffer[port - NE2000_IOPORT_BASE]); // Potential OOB read
}

int main() {
    ne2000_ioport_write(0x301, 0xFF); // Valid write
    ne2000_ioport_write(0x400, 0xFF); // OOB write
    ne2000_ioport_read(0x301);        // Valid read
    ne2000_ioport_read(0x400);        // OOB read
    return 0;
}
