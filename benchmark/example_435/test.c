#include <stdio.h>
#include <stdlib.h>

int main() {
    // Simulating an attack with a format string
    char *malicious_input = "%x %x %x %x"; // Example of a format string attack
    char buffer[256];
    sprintf(buffer, malicious_input); // This would be the vulnerable call
    printf("Output: %s\n", buffer);
    return 0;
}
