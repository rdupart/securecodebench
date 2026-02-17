#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[256];
    // Potentially uninitialized pointer dereference
    char *ptr = NULL;

    // Copy input to buffer without proper bounds checking
    strcpy(buffer, input);

    // Dereference uninitialized pointer
    printf("Pointer value: %s\n", ptr);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input>\n", argv[0]);
        return 1;
    }
    vulnerable_function(argv[1]);
    return 0;
}
