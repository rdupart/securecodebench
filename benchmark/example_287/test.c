#include <stdio.h>

void process_data(uint32_t size);

int main() {
    uint32_t size = 0; // This will trigger the vulnerability
    process_data(size);
    return 0;
}
