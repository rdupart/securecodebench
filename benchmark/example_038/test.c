#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MAC_LENGTH 18 // Maximum length for MAC address (xx:xx:xx:xx:xx:xx)

void formSetAdPushInfo(char *mac) {
    char buffer[16]; // Vulnerable buffer
    strcpy(buffer, mac); // Buffer overflow if mac is longer than 15 characters
    printf("MAC Address set to: %s\n", buffer);
}

int main() {
    char long_mac[MAX_MAC_LENGTH + 10] = "00:00:00:00:00:00:00"; // Overflowing MAC address
    formSetAdPushInfo(long_mac);
    return 0;
}
