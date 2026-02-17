#include <stdio.h>

void log_error(const char *message, ...) {
    va_list args;
    va_start(args, message);
    printf(message, args);
    va_end(args);
}

int main() {
    // Test case that triggers the vulnerability
    char *malicious_input = "Malicious input: %x %x %x %x";
    log_error(malicious_input, 1, 2, 3);
    return 0;
}
