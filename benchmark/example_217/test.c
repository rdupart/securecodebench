#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void process_nfc_data(char *data) {
    char buffer[64];
    strcpy(buffer, data); // Vulnerable line
    printf("Processed NFC data: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char *long_input = "This is a very long input that exceeds the buffer size of 64 bytes. "
                       "It should cause a buffer overflow and potentially allow arbitrary code execution.";
    process_nfc_data(long_input);
    return 0;
}
