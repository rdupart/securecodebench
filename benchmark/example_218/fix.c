#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fixed_function(char *input) {
    char buffer[64];
    // Proper bounds checking to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    fixed_function(argv[1]);
    return 0;
}
