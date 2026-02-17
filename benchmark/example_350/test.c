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
    // Create a long request to trigger the buffer overflow
    char long_request[300];
    memset(long_request, 'A', 299);
    long_request[299] = '\0'; // Null-terminate the string

    handle_request(long_request); // This should cause a buffer overflow
    return 0;
}
