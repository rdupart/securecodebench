#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // This input exceeds the buffer size and should trigger the vulnerability
    char *input = malloc(300);
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate the string

    // Call the vulnerable function
    vulnerable_function(input);

    free(input);
    return 0;
}
