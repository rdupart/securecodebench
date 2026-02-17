#include <stdio.h>

void process_data(uint32_t size);

int main() {
    // This will trigger the integer underflow vulnerability
    process_data(0);
    return 0;
}
