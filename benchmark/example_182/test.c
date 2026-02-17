#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_mxit_message(const char *message) {
    char buffer[64];
    strcpy(buffer, message); // Vulnerable line
    printf("Processed message: %s\n", buffer);
}

int main() {
    // This crafted message is designed to overflow the buffer
    char crafted_message[128] = "This is a crafted message that exceeds the buffer size and causes overflow.";
    handle_mxit_message(crafted_message); // Trigger the vulnerability
    return 0;
}
