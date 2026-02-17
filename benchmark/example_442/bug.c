#include <stdio.h>

void bad_format(char *input) {
    // Vulnerable to format string attack
    printf(input); // Unsanitized input used directly
}

void bad_format_imginfo(char *info) {
    // Another vulnerable function
    printf(info); // Unsanitized input used directly
}

int main() {
    char *vulnerable_input = "User input: %s";
    bad_format(vulnerable_input);
    return 0;
}
