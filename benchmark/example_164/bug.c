#include <stdio.h>
#include <stdarg.h>

void log_error(const char *message, ...) {
    va_list args;
    va_start(args, message);
    // Vulnerable to format string injection
    printf(message, args);
    va_end(args);
}

int main() {
    // Simulating an error log with user-controlled input
    char *user_input = "User input: %s";
    log_error(user_input, "This is a test error message");
    return 0;
}
