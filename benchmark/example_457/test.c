#include <stdio.h>
#include <stdlib.h>

int main() {
    // This regex contains a subroutine call which is vulnerable
    const char *vulnerable_regex = "(?1)";
    printf("Testing vulnerable regex: %s\n", vulnerable_regex);
    // Normally, this would invoke the vulnerable function
    // execute_regex(vulnerable_regex); // Uncomment to test the vulnerability
    return 0;
}
