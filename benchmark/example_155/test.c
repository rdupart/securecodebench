#include <stdio.h>
#include <stdint.h>

void process_bluetooth_data(uint32_t length, uint8_t *data);

int main() {
    uint8_t data[512];
    process_bluetooth_data(600, data); // Safe call
    process_bluetooth_data(2000, data); // Unsafe call, triggers overflow
    return 0;
}
