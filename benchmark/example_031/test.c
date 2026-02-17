#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void GetParentControlInfo(char *mac) {
    char buffer[32];
    strcpy(buffer, mac); // Vulnerable line
    printf("MAC Address: %s\n", buffer);
}

int main() {
    // This input is designed to overflow the buffer
    char *long_mac = "00:00:00:00:00:00:00:00:00:00:00:00:00:00:00:00";
    GetParentControlInfo(long_mac);
    return 0;
}
