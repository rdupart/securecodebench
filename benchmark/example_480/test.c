#include <stdio.h>

void load_resources(uint32_t image_entry_size);

int main() {
    // This test case triggers the vulnerability
    load_resources(0); // Should not crash
    return 0;
}
