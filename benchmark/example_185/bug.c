#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(char *url) {
    char *buffer = malloc(256);
    if (buffer == NULL) {
        return;
    }

    strcpy(buffer, url); // Vulnerable to buffer overflow if url is too long

    // Simulate processing the request
    printf("Processing URL: %s\n", buffer);

    free(buffer); // First free

    // Vulnerability: double free if process_request is called again with the same buffer
    free(buffer); // Second free, leads to use-after-free
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        process_request(argv[1]);
    }
    return 0;
}
