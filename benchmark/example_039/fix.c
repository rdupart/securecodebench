#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void formSetRemoteDhcpForAp(const char *startip, const char *endip, const char *leasetime, const char *gateway, const char *dns1, const char *dns2) {
    char buffer[BUFFER_SIZE];

    // Fixed: bounds checking on input
    if (snprintf(buffer, sizeof(buffer), "Setting DHCP: Start IP: %s, End IP: %s, Lease Time: %s, Gateway: %s, DNS1: %s, DNS2: %s\n",
                 startip, endip, leasetime, gateway, dns1, dns2) >= BUFFER_SIZE) {
        fprintf(stderr, "Input data is too long.\n");
        return;
    }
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
