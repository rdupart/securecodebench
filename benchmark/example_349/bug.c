#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void handle_request(char *request) {
    char buffer[BUFFER_SIZE];
    
    // Vulnerable to buffer overflow if request is larger than BUFFER_SIZE
    strcpy(buffer, request);
    
    printf("Handled request: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <http_request>\n", argv[0]);
        return 1;
    }
    
    handle_request(argv[1]);
    return 0;
}
