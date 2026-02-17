#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_request(char *webSiteId) {
    char buffer[64];
    strcat(buffer, webSiteId);
    printf("Website ID: %s\n", buffer);
}

int main() {
    // This input is designed to overflow the buffer
    char *input = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    handle_request(input);
    return 0;
}
