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

void roaming_read(int index);
void roaming_write(int index, const char *msg);

int main() {
    connections[0] = malloc(sizeof(Connection));
    connections[0]->fd = 1; // STDOUT for demonstration

    // Triggering the vulnerability
    char *large_msg = malloc(512);
    memset(large_msg, 'A', 511);
    large_msg[511] = '\0'; // Null-terminate
    roaming_write(0, large_msg); // This could overflow
    roaming_read(0); // This could also overflow

    free(large_msg);
    free(connections[0]);
    return 0;
}
