#include <stdio.h>

void display_message(const char *message) {
    // Fixed by using a format specifier to prevent format string vulnerability
    printf("%s", message); // Correct usage of printf
}

int main() {
    char *input = "User input: %s"; // Simulating user input
    display_message(input);
    return 0;
}
