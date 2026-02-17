#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char exploit[100];
    memset(exploit, 'A', 99); // Create an overflow input
    exploit[99] = '\0'; // Null-terminate
    // This should trigger the overflow in the vulnerable code
    char *args[] = {"program_name", exploit};
    handle_request(args[1]); // Call the vulnerable function directly
    return 0;
}
