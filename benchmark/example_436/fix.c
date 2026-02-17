#include <stdio.h>
#include <string.h>

void set_prompt(const char *input) {
    char prompt[256];
    // Properly handle user input to avoid format string vulnerability
    snprintf(prompt, sizeof(prompt), "%s", input);  // Use a format specifier
    printf("%s\n", prompt);  // Safe output
}

int main() {
    char user_input[512];
    // Simulating user input
    printf("Enter your prompt: ");
    fgets(user_input, sizeof(user_input), stdin);
    // Remove newline character
    user_input[strcspn(user_input, "\n")] = 0;
    set_prompt(user_input);
    return 0;
}
