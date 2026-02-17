#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char exploit_input[100];
    memset(exploit_input, 'A', 99); // Fill with 'A's
    exploit_input[99] = '\0'; // Null-terminate
    // This should trigger the buffer overflow in the vulnerable code
    printf("Triggering vulnerability with input: %s\n", exploit_input);
    handle_request(exploit_input); // Call to vulnerable function
    return 0;
}
