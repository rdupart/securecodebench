#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_telnet_login() {
    char *greeting = getenv("ipcom.shell.greeting");
    if (greeting != NULL) {
        // Fixed: Use a safe format string
        printf("%s\n", greeting); // Prevents format string vulnerability
    } else {
        printf("Welcome to IPCOMShell!\n");
    }
}

int main() {
    handle_telnet_login();
    return 0;
}
