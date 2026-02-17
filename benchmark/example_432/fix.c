#include <stdio.h>
#include <stdarg.h>
#include <string.h>

void safe_function(const char *format, ...) {
    char buffer[100];
    va_list args;
    va_start(args, format);
    // Use vsnprintf to prevent buffer overflow
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    printf("%s\n", buffer);
}

int main() {
    safe_function("Hello %s", "World");
    return 0;
}
