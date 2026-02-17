#include <stdio.h>
#include <string.h>

void sub_42261C(const char *ip6addr) {
    char buffer[16]; // Buffer size for IPv6 address
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, ip6addr, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate the string
    printf("IP Address: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ip6addr>\n", argv[0]);
        return 1;
    }
    sub_42261C(argv[1]);
    return 0;
}
