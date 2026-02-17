#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

void fixed_function(uint32_t input) {
    if (input > (UINT32_MAX / 4)) { // Check for potential overflow
        printf("Input too large\n");
        return;
    }
    uint32_t size = input * 4;
    char *buffer = malloc(size);
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    // Use the buffer
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = 'A'; // Safe usage
    }
    buffer[size - 1] = '\0'; // Null-terminate the string
    printf("%s\n", buffer);
    free(buffer);
}

int main() {
    uint32_t input;
    printf("Enter a number: ");
    scanf("%u", &input);
    fixed_function(input);
    return 0;
}
