#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONNECTIONS 100

typedef struct {
    int fd;
    char *data;
} Connection;

Connection *connections[MAX_CONNECTIONS];

void roaming_read(int index) {
    if (index < 0 || index >= MAX_CONNECTIONS || connections[index] == NULL) {
        return;
    }
    
    // Vulnerability: If data is not properly managed, this can lead to buffer overflow.
    char buffer[256];
    int len = read(connections[index]->fd, buffer, 512); // Reading more than buffer size
    if (len > 0) {
        buffer[len] = '\0'; // Null-terminate the string
        printf("Data read: %s\n", buffer);
    }
}

void roaming_write(int index, const char *msg) {
    if (index < 0 || index >= MAX_CONNECTIONS || connections[index] == NULL) {
        return;
    }
    
    // Vulnerability: Writing without checking the length can lead to overflow.
    write(connections[index]->fd, msg, strlen(msg) + 1); // Potential overflow
}

int main() {
    // Example usage
    connections[0] = malloc(sizeof(Connection));
    connections[0]->fd = 1; // STDOUT for demonstration
    roaming_write(0, "Hello, World!");
    roaming_read(0);
    free(connections[0]);
    return 0;
}
