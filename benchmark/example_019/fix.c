#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_function(const char *input) {
    char buffer[64];
    // Proper bounds checking to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate to prevent overflow
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_string>\n", argv[0]);
        return 1;
    }
    safe_function(argv[1]);
    return 0;
}
