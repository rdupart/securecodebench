#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input could exploit the format string vulnerability
    char *malicious_input = "%x %x %x %x";
    char *argv[] = {"vulnerable_program", malicious_input};
    execute_command(malicious_input); // Call the vulnerable function directly for testing
    return 0;
}
