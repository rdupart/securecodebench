#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(char *url) {
    char *buffer = malloc(256);
    if (buffer == NULL) {
        return;
    }

    strcpy(buffer, url); // Ensure url is safe

    // Simulate processing the request
    printf("Processing URL: %s\n", buffer);

    // Properly free the buffer only once
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        process_request(argv[1]);
    }
    return 0;
}
