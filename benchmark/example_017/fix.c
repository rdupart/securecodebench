#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fixed_function(char *input) {
    char buffer[256];
    // Initialize pointer to avoid dereferencing NULL
    char *ptr = "Initialized pointer";

    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate to avoid overflow

    printf("Pointer value: %s\n", ptr);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input>\n", argv[0]);
        return 1;
    }
    fixed_function(argv[1]);
    return 0;
}
