#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(int size) {
    char *buffer;

    // Vulnerable: size is not checked against the actual buffer allocation
    buffer = (char *)malloc(size * sizeof(char));

    // Simulate a buffer overflow by writing beyond the allocated buffer
    for (int i = 0; i <= size; i++) {
        buffer[i] = 'A'; // Off-by-one error
    }

    printf("Buffer content: %s\n", buffer);
    free(buffer);
}

int main() {
    vulnerable_function(10);
    return 0;
}
