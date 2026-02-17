#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input is larger than the buffer size to trigger the overflow
    char *input = malloc(300);
    memset(input, 'A', 299);
    input[299] = '\0'; // Null terminate

    // Call the vulnerable function
    vulnerable_function(input);
    
    free(input);
    return 0;
}
