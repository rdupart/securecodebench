#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_mxit_message(const char *message) {
    char buffer[64];
    
    // Vulnerable code: copying data without bounds checking
    strcpy(buffer, message);
    
    // Use the buffer (potentially unsafe)
    printf("Processed message: %s\n", buffer);
}

int main() {
    // Simulating a crafted message that exceeds buffer size
    char crafted_message[128] = "This is a crafted message that exceeds the buffer size and causes overflow.";
    handle_mxit_message(crafted_message);
    return 0;
}
