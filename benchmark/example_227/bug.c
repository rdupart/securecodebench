#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIR_MAC_AUTH_CHALLENGE_LENGTH 128

void process_auth_challenge(const char *challenge) {
    char buffer[SIR_MAC_AUTH_CHALLENGE_LENGTH];
    
    // Vulnerable: does not check the length of the challenge
    strcpy(buffer, challenge);
    
    printf("Processed challenge: %s\n", buffer);
}

int main() {
    // Simulate a challenge that exceeds the buffer size
    char *long_challenge = malloc(253);
    memset(long_challenge, 'A', 252);
    long_challenge[252] = '\0'; // Null-terminate

    process_auth_challenge(long_challenge);
    
    free(long_challenge);
    return 0;
}
