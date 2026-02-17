#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_REBOOT_TIME 256

void formSetRebootTimer(char *rebootTime) {
    char buffer[MAX_REBOOT_TIME]; // Safe buffer size
    // Safe copy with boundary checking
    strncpy(buffer, rebootTime, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate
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
