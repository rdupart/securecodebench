#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} PongRequest;

void process_pong_request(PongRequest *req) {
    printf("Processing pong request: %s\n", req->data);
    free(req->data); // First free
    free(req->data); // Second free, triggers vulnerability
}

int main() {
    PongRequest *req = malloc(sizeof(PongRequest));
    req->data = malloc(100);
    strcpy(req->data, "Pong response data");

    // Trigger the vulnerability
    process_pong_request(req);

    free(req); // This line may not be reached due to the vulnerability
    return 0;
}
