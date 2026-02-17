#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handlePPTPServer(char *ip1) {
    char buffer[64]; // Fixed-size buffer
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, ip1, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate the string
    printf("Configured PPTP Server IP: %s\n", buffer);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ip1>\n", argv[0]);
        return 1;
    }
    handlePPTPServer(argv[1]);
    return 0;
}
