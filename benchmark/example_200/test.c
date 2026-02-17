#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void process_data(char *input) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, input); // Vulnerable to overflow
    printf("Processed data: %s\n", buffer);
}

int main() {
    // This input is designed to overflow the buffer
    char *input = (char *)malloc(100);
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate
    process_data(input);
    free(input);
    return 0;
}
