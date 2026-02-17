#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_jpeg2000_data(const unsigned char *data, size_t size);

int main() {
    // Simulating crafted JPEG 2000 data
    unsigned char crafted_data[200]; // Larger than the buffer
    memset(crafted_data, 'A', sizeof(crafted_data));

    // Call the vulnerable function to trigger the overflow
    process_jpeg2000_data(crafted_data, sizeof(crafted_data));

    return 0;
}
