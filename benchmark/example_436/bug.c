#include <stdio.h>
#include <string.h>

void set_prompt(const char *input) {
    char prompt[256];
    // Vulnerable: user-controlled input used as a format string
    snprintf(prompt, sizeof(prompt), input);
    printf(prompt);  // This can lead to format string vulnerability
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
