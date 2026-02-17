#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handlePPTPServer(char *ip1) {
    char buffer[64]; // Fixed-size buffer
    strcpy(buffer, ip1); // Vulnerable line
    printf("Configured PPTP Server IP: %s\n", buffer);
}

int main() {
    char exploit_string[100];
    memset(exploit_string, 'A', sizeof(exploit_string) - 1);
    exploit_string[99] = '\0'; // Null-terminate
    handlePPTPServer(exploit_string); // This will cause a buffer overflow
    return 0;
}
