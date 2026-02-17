#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

void formSetRemoteInternetLanInfo(char *portIp, char *portMask, char *portGateWay, char *portDns, char *portSecDns) {
    char buffer[MAX_LEN];

    // Vulnerable to buffer overflow if input exceeds MAX_LEN
    snprintf(buffer, sizeof(buffer), "IP: %s, Mask: %s, Gateway: %s, DNS: %s, SecDNS: %s", 
             portIp, portMask, portGateWay, portDns, portSecDns);
    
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
