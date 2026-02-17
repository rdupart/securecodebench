#include <stdio.h>

void vulnerable_function(const char *user_input) {
    printf(user_input);
}

int main() {
    // Test case that triggers the vulnerability
    char *malicious_input = "%x %x %x %x\n";
    vulnerable_function(malicious_input);
    return 0;
}
