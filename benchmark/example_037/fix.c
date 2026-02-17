#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VLAN_INFO 256

void formSetRemoteVlanInfo(const char *id, const char *vlan, const char *port) {
    char buffer[MAX_VLAN_INFO];
    
    // Properly limit the length of each input to prevent overflow
    snprintf(buffer, sizeof(buffer), "ID: %.32s, VLAN: %.32s, Port: %.32s", id, vlan, port);
    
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
