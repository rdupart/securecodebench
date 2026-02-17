#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input could lead to a format string vulnerability
    char *malicious_input = "%x %x %x %x";
    printf("Testing vulnerable code with input: %s\n", malicious_input);
    return 0;
}
