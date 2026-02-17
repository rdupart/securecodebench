#include <stdio.h>
#include <stdlib.h>

void parse8BIM(unsigned char *data, size_t length);

int main() {
    // Crafting a test case that triggers the vulnerability
    unsigned char data[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    parse8BIM(data, sizeof(data)); // This should not crash
    return 0;
}
