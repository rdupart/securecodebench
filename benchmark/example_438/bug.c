#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_telnet_login() {
    char *greeting = getenv("ipcom.shell.greeting");
    if (greeting != NULL) {
        // Vulnerable to format string attack
        printf(greeting); // User-controlled format string
    } else {
        printf("Welcome to IPCOMShell!\n");
    }
}

int main() {
    handle_telnet_login();
    return 0;
}
