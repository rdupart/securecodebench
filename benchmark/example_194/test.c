#include <stdio.h>
#include <string.h>

void process_lldp_message(const char *message) {
    printf(message); // Vulnerable function
}

int main() {
    char user_input[256];
    // Crafting input to exploit the format string vulnerability
    strncpy(user_input, "User provided message: %x %x %x\n", sizeof(user_input));
    process_lldp_message(user_input); // This should trigger the vulnerability
    return 0;
}
