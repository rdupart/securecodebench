#include <stdio.h>
#include <string.h>

#define MAX_BIND_IP_LEN 16

void SetIpBind(char *ip) {
    char buffer[32];
    // Vulnerable sprintf usage leading to potential buffer overflow
    sprintf(buffer, "Binding IP: %s", ip);
    printf("%s\n", buffer);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        SetIpBind(argv[1]); // User-controlled input
    }
    return 0;
}
