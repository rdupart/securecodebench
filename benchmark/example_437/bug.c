#include <stdio.h>
#include <string.h>

void handler_ipcom_shell_pwd(const char *current_dir) {
    // Vulnerable code: using current_dir directly in printf
    printf("Current directory: %s\n", current_dir);
}

int main() {
    // Simulating a scenario where an attacker could control the input
    char user_input[256];
    printf("Enter current directory: ");
    fgets(user_input, sizeof(user_input), stdin);
    // Remove newline character
    user_input[strcspn(user_input, "\n")] = 0;
    
    handler_ipcom_shell_pwd(user_input);
    return 0;
}
