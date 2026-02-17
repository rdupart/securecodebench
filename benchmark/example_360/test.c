#include <stdio.h>
#include <stdlib.h>

int main() {
    // Creating a test case that triggers the vulnerability
    unsigned char crafted_input[300]; // Larger than buffer
    for (int i = 0; i < 300; i++) {
        crafted_input[i] = (unsigned char)i;
    }

    // Call the vulnerable function
    ZIPEncode(crafted_input, 300); // This will cause a buffer over-read
    return 0;
}
