#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} PongRequest;

void process_pong_request(PongRequest *req) {
    // Simulate processing the request
    printf("Processing pong request: %s\n", req->data);

    // Proper fix: Set pointer to NULL after freeing
    free(req->data); // First free
    req->data = NULL; // Avoid double free
}

int main() {
    PongRequest *req = malloc(sizeof(PongRequest));
    req->data = malloc(100);
    strcpy(req->data, "Pong response data");

    process_pong_request(req);

    free(req->data); // Ensure we only free once
    free(req); // Free the request structure
    return 0;
}
