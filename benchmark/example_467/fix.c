#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *page) {
    char buffer[64];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, page, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate the buffer
    printf("Handled request for page: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <page>\n", argv[0]);
        return 1;
    }
    handle_request(argv[1]);
    return 0;
}
