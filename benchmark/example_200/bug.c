#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void process_data(char *input) {
    char buffer[BUFFER_SIZE];
    // Vulnerable: no bounds checking on input length
    strcpy(buffer, input); // Potential buffer overflow
    printf("Processed data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    process_data(argv[1]);
    return 0;
}
