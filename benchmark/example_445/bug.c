#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} PongRequest;

void process_pong_request(PongRequest *req) {
    // Simulate processing the request
    printf("Processing pong request: %s\n", req->data);

    // Vulnerability: Freeing memory twice
    free(req->data); // First free
    // Some logic that might lead to a second free
    free(req->data); // Second free, use after free
}

int main() {
    PongRequest *req = malloc(sizeof(PongRequest));
    req->data = malloc(100);
    strcpy(req->data, "Pong response data");

    process_pong_request(req);

    free(req); // Free the request structure
    return 0;
}
