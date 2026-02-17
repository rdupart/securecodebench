#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void handle_request(char *request) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, request); // Vulnerable line
    printf("Request handled: %s\n", buffer);
}

int main() {
    char large_request[300];
    memset(large_request, 'A', 299);
    large_request[299] = '\0'; // Null-terminate

    handle_request(large_request); // This will trigger the vulnerability
    return 0;
}
