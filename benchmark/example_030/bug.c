#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_REBOOT_TIME 256

void formSetRebootTimer(char *rebootTime) {
    char buffer[128]; // Vulnerable buffer
    // Potentially unsafe copy
    strcpy(buffer, rebootTime); // Buffer overflow vulnerability
    printf("Reboot timer set to: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <reboot_time>\n", argv[0]);
        return 1;
    }
    formSetRebootTimer(argv[1]);
    return 0;
}
