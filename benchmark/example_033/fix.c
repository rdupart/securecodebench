#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *webSiteId) {
    char buffer[64]; // Fixed-size buffer
    // Use snprintf to prevent buffer overflow
    snprintf(buffer, sizeof(buffer), "%s", webSiteId);
    printf("Website ID: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <webSiteId>\n", argv[0]);
        return 1;
    }
    handle_request(argv[1]);
    return 0;
}
