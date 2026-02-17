#include <stdio.h>

void print_message(const char *msg) {
    // Vulnerable to format string attack
    printf(msg);
}

int main() {
    // This input could exploit the vulnerability
    char *user_input = "User input: %x %x %x\n";
    print_message(user_input);
    return 0;
}
