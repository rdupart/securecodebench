#include <stdio.h>

void display_message(const char *message) {
    // Vulnerable to format string attack
    printf(message); // Incorrect usage of printf
}

int main() {
    char *input = "User input: %s"; // Simulating user input
    display_message(input);
    return 0;
}
