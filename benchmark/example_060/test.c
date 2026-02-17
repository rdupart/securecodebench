#include <stdio.h>
#include <stdlib.h>

void processArrayBuffer(size_t length);

int main() {
    // This test case triggers the vulnerability
    processArrayBuffer(0); // Should demonstrate the vulnerability
    return 0;
}
