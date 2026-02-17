#include <stdio.h>
#include <string.h>

int main() {
    // This input simulates an attack vector
    char *malicious_input = "attacker_input%p%p%p";
    printf("Testing with input: %s\n", malicious_input);
    
    // Call the vulnerable function
    handler_ipcom_shell_pwd(malicious_input);
    return 0;
}
