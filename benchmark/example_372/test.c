#include <stdio.h>
#include <stdlib.h>

void xrow_header_decode(int key_index);

int main() {
    // This test case triggers the vulnerability
    xrow_header_decode(12); // Should print an error message instead of crashing
    return 0;
}
