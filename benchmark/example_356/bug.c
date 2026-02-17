#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 64

void idna_to_ascii_4i(const char *input) {
    char buffer[32]; // Vulnerable buffer
    if (strlen(input) > MAX_INPUT_LENGTH) {
        // Potential out-of-bounds read
        printf("Input too long\n");
        return;
    }
    // Simulate processing input
    strcpy(buffer, input); // Vulnerability: no bounds checking
    printf("Processed input: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        idna_to_ascii_4i(argv[1]);
    }
    return 0;
}
