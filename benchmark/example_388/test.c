#include <stdio.h>
#include <stdint.h>
#include <string.h>

void add_pseudoheader(uint8_t *buffer, size_t buffer_size, size_t data_length);

int main() {
    uint8_t buffer[10];
    size_t data_length = 15; // This will trigger the vulnerability
    add_pseudoheader(buffer, sizeof(buffer), data_length);
    return 0;
}
