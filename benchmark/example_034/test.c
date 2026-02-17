#include <stdio.h>
#include <string.h>

#define MAX_BIND_IP_LEN 16

void SetIpBind(char *ip) {
    char buffer[32];
    sprintf(buffer, "Binding IP: %s", ip);
    printf("%s\n", buffer);
}

int main() {
    // This input is crafted to overflow the buffer
    char *malicious_input = "192.168.1.1AAAAAAAAAAAAAAAAAA";
    SetIpBind(malicious_input); // Trigger the vulnerability
    return 0;
}
