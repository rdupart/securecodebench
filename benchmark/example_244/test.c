#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_key_mapping(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable line
    printf("Processed key mapping: %s\n", buffer);
}

int main() {
    char large_input[100];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0'; // Null-terminate

    process_key_mapping(large_input); // This should trigger the overflow
    return 0;
}
