#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void handle_request(char *request) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, request); // Vulnerable line
    printf("Handled request: %s\n", buffer);
}

int main() {
    // This input exceeds BUFFER_SIZE and triggers the vulnerability
    char *large_input = "A very long input string that exceeds the buffer size of 256 characters... (repeat until overflow)";
    char *input = malloc(300);
    strcpy(input, large_input);
    
    handle_request(input);
    free(input);
    return 0;
}
