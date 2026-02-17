#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char *input = malloc(300); // Allocate more than the buffer size
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    process_request(input);
    
    free(input);
    return 0;
}
