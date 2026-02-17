#include <stdio.h>
#include <string.h>

void process_lldp_message(const char *message) {
    // Fixed: Use a format specifier to prevent format string vulnerability
    printf("%s", message); // Proper use of printf with a format specifier
}

int main() {
    char user_input[256];
    // Simulating receiving a message from LLDP
    strncpy(user_input, "User provided message: %s\n", sizeof(user_input));
    process_lldp_message(user_input);
    return 0;
}
