#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void handle_request(char *request) {
    char buffer[BUFFER_SIZE];
    
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, request, BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null-terminate the buffer
    
    printf("Request handled: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <request>\n", argv[0]);
        return 1;
    }
    
    handle_request(argv[1]);
    return 0;
}
