#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_form_data(const char *input) {
    char buffer[256];
    strcpy(buffer, input); // Vulnerable line
    printf("Processed data: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char *long_input = malloc(300);
    memset(long_input, 'A', 299);
    long_input[299] = '\0'; // Null-terminate the string

    process_form_data(long_input);
    free(long_input);
    return 0;
}
