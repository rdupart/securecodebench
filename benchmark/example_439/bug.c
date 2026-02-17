#include <stdio.h>

void vulnerable_function(const char *user_input) {
    // Vulnerable to format string attack
    printf(user_input);
}

int main() {
    char *input = "User input: %s\n";
    vulnerable_function(input);
    return 0;
}
