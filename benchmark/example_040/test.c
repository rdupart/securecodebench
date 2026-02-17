#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input is designed to overflow the buffer
    char *malicious_input = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    execute_command(malicious_input);
    return 0;
}
