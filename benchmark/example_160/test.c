#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input would trigger the vulnerability in the original code.
    char *malicious_input = "ls; echo 'Compromised!'";
    char command[256];
    snprintf(command, sizeof(command), "echo '%s'", malicious_input);
    system(command); // This would execute both commands in the vulnerable code
    return 0;
}
