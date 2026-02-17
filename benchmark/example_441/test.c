#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input can trigger the vulnerability
    char *malicious_input = "%x%x%x%x%x%x%x%x%x%x%x%x%x%x%x%x";
    printf("Testing with malicious input: %s\n", malicious_input);
    // Call the vulnerable function directly for testing
    process_request(malicious_input);
    return 0;
}
