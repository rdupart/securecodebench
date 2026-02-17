#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIP_MESSAGE_LENGTH 1024

void process_sip_message(char *message) {
    int message_length = strlen(message);
    
    // Fixed: Check for overflow before allocating memory
    if (message_length > MAX_SIP_MESSAGE_LENGTH) {
        printf("SIP message too long\n");
        return;
    }
    
    // Safe allocation
    char *buffer = (char *)malloc(message_length + 1);
    if (buffer == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    
    // Copy the message into the buffer
    strncpy(buffer, message, message_length);
    buffer[message_length] = '\0'; // Ensure null-termination
    printf("Processed SIP message: %s\n", buffer);
    
    free(buffer);
}

int main() {
    char sip_message[MAX_SIP_MESSAGE_LENGTH + 1]; // Correct size
    memset(sip_message, 'A', sizeof(sip_message) - 1);
    sip_message[sizeof(sip_message) - 1] = '\0'; // Null-terminate

    process_sip_message(sip_message);
    return 0;
}
