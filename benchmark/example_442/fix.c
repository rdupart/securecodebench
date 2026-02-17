#include <stdio.h>

void safe_format(const char *input) {
    // Fixed: Use a format specifier to prevent format string vulnerability
    printf("%s", input); // Input is now sanitized
}

void bad_format_imginfo(const char *info) {
    // Another fixed function
    printf("%s", info); // Input is now sanitized
}

int main() {
    const char *safe_input = "User input: safe string";
    safe_format(safe_input);
    return 0;
}
