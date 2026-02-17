#include <stdio.h>
#include <stdarg.h>

void vulnerable_format(const char *format, ...) {
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    printf("%s\n", buffer);
}

int main() {
    // User-controlled input that can lead to a format string vulnerability
    char *user_input = "%x %x %x %x"; // Malicious format string
    vulnerable_format(user_input);
    return 0;
}
