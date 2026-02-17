#include <stdio.h>

int main() {
    // This input can trigger the vulnerability
    char *malicious_input = "%x %x %x %x";
    printf("Testing vulnerable function with input: %s\n", malicious_input);
    return 0;
}
