#include <stdio.h>
#include <stdlib.h>

int main() {
    // Simulate a format string attack
    char *malicious_input = "%x%x%x%x"; // Example of a malicious format string
    char buffer[256];
    sprintf(buffer, malicious_input); // This would be the vulnerable call
    printf(buffer); // This could lead to arbitrary code execution
    return 0;
}
