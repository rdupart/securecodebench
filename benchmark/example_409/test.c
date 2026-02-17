#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *body;
    size_t body_length;
} request_t;

void process_request(request_t *req);

int main() {
    request_t *req = malloc(sizeof(request_t));
    req->body = NULL; // Trigger the vulnerability
    req->body_length = 10; // Length is set

    process_request(req); // This should cause a crash

    free(req);
    return 0;
}
