#include <stdio.h>
#include <string.h>

void fixed_function(const char *input) {
    char buffer[100];
    // Properly handle the input to avoid format string vulnerability
    snprintf(buffer, sizeof(buffer), "%s", input);
    printf("%s", buffer);  // Safe use of printf
}

int main() {
    const char *user_input = "Hello, World!"; // Simulated user input
    fixed_function(user_input);
    return 0;
}
