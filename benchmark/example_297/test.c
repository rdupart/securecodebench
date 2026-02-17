#include <stdio.h>
#include <stdint.h>
#include <string.h>

void test_vulnerability() {
    uint32_t imagelength = 100;
    uint32_t rowsperstrip = 20;
    uint8_t buf[50];
    memset(buf, 0, sizeof(buf));
    // Call the vulnerable function with parameters that may lead to overflow
    vulnerable_function(NULL, imagelength, rowsperstrip, buf, sizeof(buf));
}

int main() {
    test_vulnerability();
    return 0;
}
