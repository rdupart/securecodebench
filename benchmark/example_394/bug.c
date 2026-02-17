#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIP_MESSAGE_LENGTH 1024

void process_sip_message(char *message) {
    int message_length = strlen(message);
    
    // Vulnerable code: potential integer overflow
    if (message_length > MAX_SIP_MESSAGE_LENGTH) {
        printf("SIP message too long\n");
        return;
    }
    
    char *buffer = (char *)malloc(message_length + 1);
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    
    // Copy the message into the buffer
    strcpy(buffer, message);
    printf("Processed SIP message: %s\n", buffer);
    
    free(buffer);
}

int main() {
    char sip_message[MAX_SIP_MESSAGE_LENGTH + 100]; // Overflow potential
    memset(sip_message, 'A', sizeof(sip_message) - 1);
    sip_message[sizeof(sip_message) - 1] = '\0'; // Null-terminate

    process_sip_message(sip_message);
    return 0;
}
