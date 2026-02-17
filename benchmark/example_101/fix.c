#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *url;
} URLRequest;

void load_url(URLRequest *request) {
    // Simulating loading a URL
    printf("Loading URL: %s\n", request->url);
}

void free_request(URLRequest *request) {
    free(request->url);
    free(request);
}

void process_request() {
    URLRequest *request = malloc(sizeof(URLRequest));
    request->url = malloc(256);
    strcpy(request->url, "http://example.com");

    // Use the request before freeing it
    load_url(request);

    // Now safely free the request
    free_request(request);
}

int main() {
    process_request();
    return 0;
}
