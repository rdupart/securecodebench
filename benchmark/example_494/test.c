#include <stdio.h>
#include <string.h>

void vulnerable_function(char *input);

int main() {
    char malicious_input[512];
    memset(malicious_input, 'A', 511);
    malicious_input[511] = '\0'; // Null-terminate
    vulnerable_function(malicious_input); // This should trigger the vulnerability
    return 0;
}
