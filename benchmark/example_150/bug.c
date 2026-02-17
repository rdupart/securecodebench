#include <stdio.h>
#include <stdint.h>

void vulnerable_function(uint32_t input) {
    uint32_t size = input * 4; // Potential integer overflow
    char *buffer = malloc(size);
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    // Use the buffer
    for (uint32_t i = 0; i < size; i++) {
        buffer[i] = 'A'; // Potential buffer overflow if input is large
    }
    buffer[size - 1] = '\0'; // Null-terminate the string
    printf("%s\n", buffer);
    free(buffer);
}

int main() {
    uint32_t input;
    printf("Enter a number: ");
    scanf("%u", &input);
    vulnerable_function(input);
    return 0;
}
