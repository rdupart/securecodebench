#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow if input is larger than buffer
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
