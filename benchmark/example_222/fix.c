#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fixed_function(int size) {
    char *buffer;

    // Properly allocate buffer with size + 1 for null terminator
    buffer = (char *)malloc((size + 1) * sizeof(char));
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Correctly limit the loop to prevent buffer overflow
    for (int i = 0; i < size; i++) {
        buffer[i] = 'A';
    }
    buffer[size] = '\0'; // Null-terminate the string

    printf("Buffer content: %s\n", buffer);
    free(buffer);
}

int main() {
    fixed_function(10);
    return 0;
}
