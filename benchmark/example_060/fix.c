#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processArrayBuffer(size_t length) {
    if (length == 0) {
        // Fix: Handle zero-length case gracefully
        printf("Error: Length must be greater than zero.\n");
        return;
    }
    char *buffer = (char *)malloc(length * sizeof(char));
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        return;
    }
    buffer[0] = 'A'; // Safe access
    printf("Buffer first element: %c\n", buffer[0]);
    free(buffer);
}

int main() {
    processArrayBuffer(0); // No longer triggers vulnerability
    return 0;
}
