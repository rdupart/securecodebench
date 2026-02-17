#include <stdio.h>
#include <stdarg.h>

void udisks_log(const char *format, ...) {
    va_list args;
    va_start(args, format);
    // Vulnerable to format string attack
    vprintf(format, args);
    va_end(args);
}

int main() {
    // Simulating a malformed filesystem label
    udisks_log("Filesystem label: %d\n", 42);
    return 0;
}
