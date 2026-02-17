#include <stdio.h>
#include <string.h>

void process_sip_message(char *message);

int main() {
    char sip_message[2048]; // Exceeds the maximum length
    memset(sip_message, 'A', sizeof(sip_message) - 1);
    sip_message[sizeof(sip_message) - 1] = '\0'; // Null-terminate

    process_sip_message(sip_message); // This should trigger the vulnerability
    return 0;
}
