#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_input(const char *input) {
    char buffer[10];
    // Vulnerable to out-of-bounds read if input is a zero byte
    if (input[0] == '\0') {
        // This will read beyond the buffer
        printf("Buffer content: %s\n", buffer);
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
