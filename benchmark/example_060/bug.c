#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processArrayBuffer(size_t length) {
    if (length == 0) {
        // Vulnerability: Zero-length transition not handled
        char *buffer = (char *)malloc(length * sizeof(char));
        // Potential out-of-bounds access
        buffer[0] = 'A'; // This line can cause a heap-based out-of-bounds write
        printf("Buffer first element: %c\n", buffer[0]);
        free(buffer);
    }
}

int main() {
    processArrayBuffer(0); // Trigger the vulnerability
    return 0;
}
