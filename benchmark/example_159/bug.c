#include <stdio.h>
#include <string.h>

void vulnerable_function(char *user_input) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), user_input);
    printf(buffer); // Using user input directly in printf
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        vulnerable_function(argv[1]);
    } else {
        printf("Usage: %s <input>\n", argv[0]);
    }
    return 0;
}
