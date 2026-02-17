#include <stdio.h>
#include <string.h>

void appGet(char *hook) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), hook);
    printf(buffer); // Incorrect usage of printf
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        appGet(argv[1]);
    } else {
        printf("Usage: %s <hook>\n", argv[0]);
    }
    return 0;
}
