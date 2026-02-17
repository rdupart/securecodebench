#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_key_mapping(const char *input) {
    char buffer[64]; // Fixed-size buffer
    // Vulnerable to buffer overflow if input is larger than 63 characters
    strcpy(buffer, input); // No bounds checking
    printf("Processed key mapping: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <key_mapping>\n", argv[0]);
        return 1;
    }
    process_key_mapping(argv[1]);
    return 0;
}
