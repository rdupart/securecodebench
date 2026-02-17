#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MAC_LENGTH 18 // Maximum length for MAC address (xx:xx:xx:xx:xx:xx)

void formSetAdPushInfo(const char *mac) {
    char buffer[MAX_MAC_LENGTH]; // Adjusted buffer size
    // Safe copy with boundary check
    if (strlen(mac) >= MAX_MAC_LENGTH) {
        fprintf(stderr, "Error: MAC address too long\n");
        return;
    }
    strncpy(buffer, mac, MAX_MAC_LENGTH - 1);
    buffer[MAX_MAC_LENGTH - 1] = '\0'; // Null-terminate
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
