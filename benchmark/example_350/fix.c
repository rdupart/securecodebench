#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void handle_request(char *request) {
    char buffer[BUFFER_SIZE];
    
    // Properly check the length of the request to prevent buffer overflow
    if (strlen(request) >= BUFFER_SIZE) {
        fprintf(stderr, "Error: Request too long\n");
        return;
    }
    
    strcpy(buffer, request);
    printf("Request handled: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <http_request>\n", argv[0]);
        return 1;
    }
    
    handle_request(argv[1]);
    return 0;
}
