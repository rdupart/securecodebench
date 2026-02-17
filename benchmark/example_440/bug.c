#include <stdio.h>

void print_message(const char *msg) {
    // Vulnerable to format string attack
    printf(msg);
}

int main() {
    char *user_input = "User input: %s\n";
    print_message(user_input);
    return 0;
}
