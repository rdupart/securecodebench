#include <stdio.h>

void display_message(const char *message) {
    printf(message); // Vulnerable code
}

int main() {
    // This input could exploit the format string vulnerability
    char *input = "User input: %x %x %x %x"; // Malicious input
    display_message(input); // Trigger the vulnerability
    return 0;
}
