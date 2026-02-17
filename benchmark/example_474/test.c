#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable line
    printf("Processed data: %s\n", buffer);
}

int main() {
    // Test case with input larger than the buffer
    char large_input[128];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[127] = '\0'; // Null terminate

    process_data(large_input); // This should trigger the vulnerability
    return 0;
}
