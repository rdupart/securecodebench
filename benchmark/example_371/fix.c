#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define MP_MAP16 0x80

int mp_check(const uint8_t *data, size_t size) {
    if (size < 2) {
        return -1; // Not enough data
    }
    
    uint16_t map_size = (data[0] << 8) | data[1];
    
    // Corrected return value check
    if (map_size * 2 + 2 > size) {
        return -1; // Correctly indicates failure
    }
    
    return 1; // Success
}

int main() {
    uint8_t packet[2] = {MP_MAP16, 0x01}; // Example packet
    int result = mp_check(packet, sizeof(packet));
    printf("Check result: %d\n", result);
    return 0;
}
