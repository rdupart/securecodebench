#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *body;
    size_t body_length;
} request_t;

void process_request(request_t *req) {
    FILE *temp_file = NULL;

    // Simulating writing the request body to a temporary file
    if (req->body_length > 0) {
        temp_file = fopen("/tmp/request_body.tmp", "w");
        if (temp_file == NULL) {
            perror("Failed to open temporary file");
            return;
        }
        fwrite(req->body, sizeof(char), req->body_length, temp_file);
        fclose(temp_file);
    }
}

int main() {
    request_t *req = malloc(sizeof(request_t));
    req->body = NULL; // Vulnerability: body is NULL
    req->body_length = 10; // Length is set

    process_request(req); // This will cause a NULL pointer dereference

    free(req);
    return 0;
}
