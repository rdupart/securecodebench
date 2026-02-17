#include <stdio.h>
#include <stdarg.h>
#include <string.h>

void safe_format(const char *format, ...) {
    char buffer[256];
    va_list args;
    va_start(args, format);
    
    // Restricting the format to avoid format string vulnerabilities
    const char *safe_format_str = "%s"; // Only allow string output
    vsnprintf(buffer, sizeof(buffer), safe_format_str, args);
    
    va_end(args);
    printf("%s\n", buffer);
}

int main() {
    // User-controlled input
    char *user_input = "Hello, World!";
    safe_format(user_input);
    return 0;
}
