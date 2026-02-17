#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void GetParentControlInfo(char *mac) {
    char buffer[32];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, mac, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("MAC Address: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <mac_address>\n", argv[0]);
        return 1;
    }
    GetParentControlInfo(argv[1]);
    return 0;
}
