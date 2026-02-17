#include <stdio.h>
#include <string.h>

void fixed_function(char *user_input) {
    char buffer[256];
    // Properly handle user input to avoid format string vulnerability
    snprintf(buffer, sizeof(buffer), "%s", user_input);
    printf("%s\n", buffer); // Use a format specifier
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        fixed_function(argv[1]);
    } else {
        printf("Usage: %s <input>\n", argv[0]);
    }
    return 0;
}
