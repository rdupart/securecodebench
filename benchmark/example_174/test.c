#include <stdio.h>

void vulnerable_format(const char *format, ...) {
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    printf("%s\n", buffer);
}

int main() {
    // Test case that triggers the vulnerability
    char *malicious_input = "%x %x %x %x"; // Malicious format string
    vulnerable_format(malicious_input);
    return 0;
}
