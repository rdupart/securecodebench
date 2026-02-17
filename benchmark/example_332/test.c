#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input contains a format string vulnerability
    char *malicious_input = "%x %x %x %x";
    char *args[] = { "vulnerable_program", malicious_input };
    CmdKeywords(malicious_input); // Call directly for testing
    return 0;
}
