#include <stdio.h>

void process_data(uint32_t user_input);

int main() {
    // Test case that triggers the vulnerability
    process_data(150); // This should print "Data length exceeds buffer size"
    return 0;
}
