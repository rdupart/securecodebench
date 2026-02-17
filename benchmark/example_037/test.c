#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VLAN_INFO 256

void formSetRemoteVlanInfo(char *id, char *vlan, char *port) {
    char buffer[MAX_VLAN_INFO];
    snprintf(buffer, sizeof(buffer), "ID: %s, VLAN: %s, Port: %s", id, vlan, port);
    printf("Setting VLAN Info: %s\n", buffer);
}

int main() {
    // This input is designed to overflow the buffer
    char *id = "12345678901234567890123456789012345678901234567890"; // 50 chars
    char *vlan = "1";
    char *port = "1";
    
    formSetRemoteVlanInfo(id, vlan, port);
    return 0;
}
