#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char large_input[300];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0'; // Null terminate

    // This should trigger the buffer overflow in the vulnerable function
    printf("Triggering vulnerability...\n");
    vulnerable_function(large_input);
    return 0;
}
