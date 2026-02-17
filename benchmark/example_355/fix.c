#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_input(const char *input) {
    char buffer[10];
    // Check for null input or zero byte input
    if (input == NULL || input[0] == '\0') {
        printf("Invalid input.\n");
        return; // Prevent out-of-bounds read
    } else {
        strncpy(buffer, input, sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
        printf("Processed input: %s\n", buffer);
    }
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        process_input(argv[1]);
    } else {
        printf("No input provided.\n");
    }
    return 0;
}
