#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_document(const char *input);

int main() {
    // This input is crafted to exceed the buffer size and trigger the vulnerability
    char *large_input = malloc(300);
    memset(large_input, 'A', 299);
    large_input[299] = '\0'; // Null-terminate

    process_document(large_input);
    free(large_input);
    return 0;
}
