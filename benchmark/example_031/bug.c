#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void GetParentControlInfo(char *mac) {
    char buffer[32];
    // Vulnerable strcpy usage, copying user input directly into a fixed-size buffer
    strcpy(buffer, mac);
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
