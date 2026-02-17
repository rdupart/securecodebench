#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_bmp_data(const unsigned char *data, size_t length);

int main() {
    // Simulated BMP data with invalid dimensions
    unsigned char bmp_data[50]; // Insufficient data
    memset(bmp_data, 0, sizeof(bmp_data));

    // This should trigger the vulnerability in the original code
    process_bmp_data(bmp_data, sizeof(bmp_data));
    return 0;
}
