#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_png_data(const unsigned char *data, size_t length);

int main() {
    // Simulated crafted PNG data
    unsigned char crafted_data[200] = "This is a crafted PNG data that is intentionally too long for the buffer.";
    process_png_data(crafted_data, sizeof(crafted_data)); // This should trigger the overflow
    return 0;
}
