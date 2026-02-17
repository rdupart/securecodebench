#include <stdio.h>
#include <string.h>

#define MAX_BIND_IP_LEN 16

void SetIpBind(const char *ip) {
    char buffer[32];
    // Use snprintf to prevent buffer overflow
    snprintf(buffer, sizeof(buffer), "Binding IP: %s", ip);
    printf("%s\n", buffer);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        // Limit input length to prevent overflow
        char ip[MAX_BIND_IP_LEN];
        strncpy(ip, argv[1], MAX_BIND_IP_LEN - 1);
        ip[MAX_BIND_IP_LEN - 1] = '\0'; // Ensure null termination
        SetIpBind(ip);
    }
    return 0;
}
