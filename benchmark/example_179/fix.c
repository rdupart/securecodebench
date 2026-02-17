#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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
    
    char buffer[256];
    ssize_t len = read(connections[index]->fd, buffer, sizeof(buffer) - 1); // Correct size
    if (len > 0) {
        buffer[len] = '\0'; // Null-terminate the string
        printf("Data read: %s\n", buffer);
    }
}

void roaming_write(int index, const char *msg) {
    if (index < 0 || index >= MAX_CONNECTIONS || connections[index] == NULL) {
        return;
    }
    
    size_t msg_len = strlen(msg);
    if (msg_len < 256) { // Ensure we do not overflow
        write(connections[index]->fd, msg, msg_len + 1); // Safe write
    }
}

int main() {
    connections[0] = malloc(sizeof(Connection));
    connections[0]->fd = 1; // STDOUT for demonstration
    roaming_write(0, "Hello, World!");
    roaming_read(0);
    free(connections[0]);
    return 0;
}
