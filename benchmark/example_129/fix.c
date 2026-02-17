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
        // Simulate some post-authentication logic
        printf("Listening on %s:%d\n", listener->address, listener->port); // Safe use
        cleanup_listener(listener);
    } else {
        cleanup_listener(listener);
    }
}

int main() {
    start_server(1);
    return 0;
}
