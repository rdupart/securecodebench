#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *input) {
    char buffer[64]; // Fixed buffer size
    // Use strlcpy to prevent buffer overflow
    strlcpy(buffer, input, sizeof(buffer));
    printf("Processed request: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    handle_request(argv[1]); // User input directly passed
    return 0;
}
