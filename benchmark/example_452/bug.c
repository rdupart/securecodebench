#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void process_request(char *input) {
    char buffer[BUFFER_SIZE];
    // Vulnerable to buffer overflow
    strcpy(buffer, input);
    printf("Processed request: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    process_request(argv[1]);
    return 0;
}
