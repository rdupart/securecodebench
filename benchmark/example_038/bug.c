#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MAC_LENGTH 18 // Maximum length for MAC address (xx:xx:xx:xx:xx:xx)

void formSetAdPushInfo(char *mac) {
    char buffer[16]; // Vulnerable buffer
    // Potentially unsafe copy
    strcpy(buffer, mac); // Buffer overflow if mac is longer than 15 characters
    printf("MAC Address set to: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <mac_address>\n", argv[0]);
        return 1;
    }
    formSetAdPushInfo(argv[1]);
    return 0;
}
