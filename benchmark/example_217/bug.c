#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void process_nfc_data(char *data) {
    char buffer[64];
    // Vulnerable to buffer overflow if data is larger than 64 bytes
    strcpy(buffer, data);
    printf("Processed NFC data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <nfc_data>\n", argv[0]);
        return 1;
    }
    process_nfc_data(argv[1]);
    return 0;
}
