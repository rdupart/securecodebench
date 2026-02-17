#include <stdio.h>
#include <string.h>

void sub_42261C(char *ip6addr) {
    char buffer[16]; // Buffer size is small for IPv6 address
    // Vulnerable to buffer overflow if ip6addr is larger than 15 characters
    strcpy(buffer, ip6addr);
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
