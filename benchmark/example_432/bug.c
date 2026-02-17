#include <stdio.h>
#include <stdarg.h>

void vulnerable_function(const char *format, ...) {
    char buffer[100];
    va_list args;
    va_start(args, format);
    // Potentially unsafe usage of vprintf
    vsprintf(buffer, format, args);
    va_end(args);
    printf("%s\n", buffer);
}

int main() {
    // Example of a format string that can lead to a buffer overflow
    vulnerable_function("Hello %s", "World");
    return 0;
}
