#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 64

void idna_to_ascii_4i(const char *input) {
    char buffer[32];
    if (strlen(input) >= MAX_INPUT_LENGTH) {
        printf("Input too long\n");
        return;
    }
    // Properly limit the copy to prevent overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Processed input: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        idna_to_ascii_4i(argv[1]);
    }
    return 0;
}
