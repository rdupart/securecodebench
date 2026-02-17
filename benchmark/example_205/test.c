#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_image(const char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable line
    printf("Processed image: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char *large_input = malloc(512);
    memset(large_input, 'A', 511);
    large_input[511] = '\0'; // Null terminate

    process_image(large_input);
    free(large_input);
    return 0;
}
