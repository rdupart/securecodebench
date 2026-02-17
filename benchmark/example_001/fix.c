#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fixed_function(char *input) {
    char buffer[100];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    // Ensure null termination
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        fixed_function(argv[1]);
    } else {
        printf("Usage: %s <input>\n", argv[0]);
    }
    return 0;
}
