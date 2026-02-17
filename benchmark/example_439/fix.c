#include <stdio.h>

void safe_function(const char *user_input) {
    // Fixed: use a format specifier to prevent format string vulnerabilities
    printf("%s", user_input);
}

int main() {
    char *input = "User input: %s\n";
    safe_function(input);
    return 0;
}
