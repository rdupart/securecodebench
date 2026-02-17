#include <stdio.h>
#include <stdlib.h>

void process_tiff_image(const char *tiff_data, size_t length);

int main() {
    // Create a test case with invalid dimensions
    char tiff_data[20] = {0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255};
    process_tiff_image(tiff_data, sizeof(tiff_data)); // This should trigger the vulnerability
    return 0;
}
