#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char exploit_input[100];
    memset(exploit_input, 'A', 99);
    exploit_input[99] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    char *args[] = {"program_name", exploit_input};
    handle_request(args[1]); // Assuming handle_request is accessible
    return 0;
}
