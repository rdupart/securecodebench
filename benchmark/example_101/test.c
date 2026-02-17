#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *url;
} URLRequest;

void load_url(URLRequest *request) {
    printf("Loading URL: %s\n", request->url);
}

void free_request(URLRequest *request) {
    free(request->url);
    free(request);
}

void trigger_vulnerability() {
    URLRequest *request = malloc(sizeof(URLRequest));
    request->url = malloc(256);
    strcpy(request->url, "http://example.com");

    // Freeing the request object
    free_request(request);

    // Attempt to access freed memory
    load_url(request); // This should trigger undefined behavior
}

int main() {
    trigger_vulnerability();
    return 0;
}
