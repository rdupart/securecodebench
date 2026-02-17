#include <stdio.h>
#include <stdlib.h>

int main() {
    // Test case that triggers the vulnerability
    char *malicious_input = "%x %x %x %x"; // Example of format string attack
    printf("Testing vulnerable function with input: %s\n", malicious_input);
    vulnerable_function(malicious_input); // Call to the vulnerable function
    return 0;
}
