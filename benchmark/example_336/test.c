#include <stdio.h>

void udisks_log(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
}

int main() {
    // Test case that triggers the vulnerability
    udisks_log("Filesystem label: %d\n", 42); // Malformed input
    return 0;
}
