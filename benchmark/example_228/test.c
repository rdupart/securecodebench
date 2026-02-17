#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RAM_SIZE 1024

void update_firmware(unsigned char *firmware_data, size_t firmware_size);

int main() {
    unsigned char firmware_data[2048]; // Simulated firmware data larger than RAM
    memset(firmware_data, 0xFF, sizeof(firmware_data));
    
    // This should trigger the vulnerability in the original code
    update_firmware(firmware_data, sizeof(firmware_data));
    
    return 0;
}
