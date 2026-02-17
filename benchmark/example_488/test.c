#include <stdio.h>
#include <string.h>
#include <stdlib.h>

extern int vulnerable_function(const char *user_input);

int main() {
    // Create an oversized input to trigger the vulnerability
    char *oversized_input = malloc(300);
    memset(oversized_input, 'A', 299);
    oversized_input[299] = '\0'; // Null-terminate

    // Call the vulnerable function
    vulnerable_function(oversized_input);

    free(oversized_input);
    return 0;
}
