#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int port;
    char *address;
} TCPListener;

void cleanup_listener(TCPListener *listener) {
    free(listener->address);
    free(listener);
}

void start_server(int enable_auth) {
    TCPListener *listener = malloc(sizeof(TCPListener));
    listener->port = 22;
    listener->address = malloc(16);
    snprintf(listener->address, 16, "0.0.0.0");

    if (enable_auth) {
        cleanup_listener(listener);
        // This line simulates the vulnerability
        printf("Listening on %s:%d\n", listener->address, listener->port); // Use after free
    }
}

int main() {
    start_server(1); // Trigger the vulnerability
    return 0;
}
