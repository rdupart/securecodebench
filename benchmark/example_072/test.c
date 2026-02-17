#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input is designed to overflow the buffer
    char *input = malloc(100);
    memset(input, 'A', 99);
    input[99] = '\0'; // Null-terminate

    // Call the vulnerable function
    vulnerable_function(input);
    
    free(input);
    return 0;
}
