#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void formSetRemoteDhcpForAp(char *startip, char *endip, char *leasetime, char *gateway, char *dns1, char *dns2) {
    char buffer[256];

    // Vulnerable: no bounds checking on input
    snprintf(buffer, sizeof(buffer), "Setting DHCP: Start IP: %s, End IP: %s, Lease Time: %s, Gateway: %s, DNS1: %s, DNS2: %s\n",
             startip, endip, leasetime, gateway, dns1, dns2);
    printf("%s", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 7) {
        printf("Usage: %s <startip> <endip> <leasetime> <gateway> <dns1> <dns2>\n", argv[0]);
        return 1;
    }
    formSetRemoteDhcpForAp(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
    return 0;
}
