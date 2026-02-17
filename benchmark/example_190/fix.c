#include <stdio.h>
#include <string.h>

void appGet(char *hook) {
    char buffer[256];
    // Properly format the string to avoid format string vulnerability
    snprintf(buffer, sizeof(buffer), "%s", hook);
    printf("%s", buffer); // Safe usage of printf
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        appGet(argv[1]);
    } else {
        printf("Usage: %s <hook>\n", argv[0]);
    }
    return 0;
}
