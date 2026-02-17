#include <stdint.h>
#include <stdio.h>

int ff_log2_16bit_c(uint16_t x) {
    if (x == 0) return -1; // log2(0) is undefined
    int log = 0;
    while (x >>= 1) {
        log++;
    }
    return log;
}

void process_aiff_file(uint8_t *data, size_t size) {
    if (size < 2) return; // Ensure there are at least 2 bytes
    uint16_t sample = *(uint16_t *)(data + size); // Vulnerable read
    int log_value = ff_log2_16bit_c(sample);
    printf("Log2 value: %d\n", log_value);
}

int main() {
    uint8_t malformed_aiff[] = {0x00, 0x01}; // Example of malformed data
    process_aiff_file(malformed_aiff, sizeof(malformed_aiff));
    return 0;
}
