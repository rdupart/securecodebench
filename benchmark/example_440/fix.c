#include <stdio.h>

void print_message(const char *msg) {
    // Properly handle format strings to prevent vulnerabilities
    printf("%s", msg);
}

int main() {
    char *user_input = "User input: %s\n";
    print_message(user_input);
    return 0;
}
