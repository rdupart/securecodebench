#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void process_rpc_request(char *request) {
    char buffer[BUFFER_SIZE];
    // Vulnerable to buffer overflow if request is larger than BUFFER_SIZE
    strcpy(buffer, request);
    printf("Processed request: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <rpc_request>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_rpc_request(argv[1]);
    return EXIT_SUCCESS;
}
