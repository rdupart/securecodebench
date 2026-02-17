#include <stdio.h>
#include <string.h>

void handler_ipcom_shell_pwd(const char *current_dir) {
    // Fixed code: using a format string to prevent format string vulnerability
    printf("Current directory: %s\n", current_dir);
}

int main() {
    char user_input[256];
    printf("Enter current directory: ");
    fgets(user_input, sizeof(user_input), stdin);
    user_input[strcspn(user_input, "\n")] = 0;

    // Validate input to ensure it does not contain format specifiers
    if (strpbrk(user_input, "%")) {
        printf("Invalid input detected.\n");
        return 1;
    }

    handler_ipcom_shell_pwd(user_input);
    return 0;
}
