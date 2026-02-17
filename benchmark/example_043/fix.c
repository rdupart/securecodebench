#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

void formSetRemoteInternetLanInfo(const char *portIp, const char *portMask, const char *portGateWay, const char *portDns, const char *portSecDns) {
    char buffer[MAX_LEN];

    // Use strncat to prevent buffer overflow
    snprintf(buffer, sizeof(buffer), "IP: %.*s, Mask: %.*s, Gateway: %.*s, DNS: %.*s, SecDNS: %.*s", 
             MAX_LEN - 1, portIp, MAX_LEN - 1, portMask, MAX_LEN - 1, portGateWay, 
             MAX_LEN - 1, portDns, MAX_LEN - 1, portSecDns);
    
    // Simulate processing the buffer
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        printf("Usage: %s <portIp> <portMask> <portGateWay> <portDns> <portSecDns>\n", argv[0]);
        return 1;
    }
    
    formSetRemoteInternetLanInfo(argv[1], argv[2], argv[3], argv[4], argv[5]);
    return 0;
}
