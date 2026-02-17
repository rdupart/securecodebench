#include <stdio.h>
#include <stdlib.h>

void process_font_data(unsigned char *data, size_t data_length);

int main() {
    // Test case to trigger the vulnerability
    unsigned char data[10] = {0xFF}; // Simulate received data
    process_font_data(data, sizeof(data)); // This should trigger the overflow
    return 0;
}
