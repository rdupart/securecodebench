#include <stdio.h>
#include <string.h>

void execute_command(const char *cmd) {
    char buffer[256];
    // Fixed: Use a safe format string
    snprintf(buffer, sizeof(buffer), "%s", cmd);
    printf("%s", buffer); // Safe output
}

int main() {
    char user_input[512];
    printf("Enter command: ");
    fgets(user_input, sizeof(user_input), stdin);
    // Remove newline character
    user_input[strcspn(user_input, "\n")] = 0;
    execute_command(user_input);
    return 0;
}
