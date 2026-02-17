#include <stdio.h>
#include <string.h>

void process_lldp_message(const char *message) {
    // Vulnerable to format string attack
    printf(message); // Improper use of printf with user-controlled input
}

int main() {
    char user_input[256];
    // Simulating receiving a message from LLDP
    strncpy(user_input, "User provided message: %s\n", sizeof(user_input));
    process_lldp_message(user_input);
    return 0;
}
