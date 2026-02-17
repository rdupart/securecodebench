#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VLAN_INFO 256

void formSetRemoteVlanInfo(char *id, char *vlan, char *port) {
    char buffer[MAX_VLAN_INFO];
    
    // Vulnerable to buffer overflow if the input exceeds buffer size
    snprintf(buffer, sizeof(buffer), "ID: %s, VLAN: %s, Port: %s", id, vlan, port);
    
    printf("Setting VLAN Info: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <id> <vlan> <port>\n", argv[0]);
        return 1;
    }
    
    formSetRemoteVlanInfo(argv[1], argv[2], argv[3]);
    return 0;
}
