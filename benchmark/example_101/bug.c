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

    // Freeing the request object
    free_request(request);

    // Use-after-free vulnerability: accessing freed memory
    load_url(request); // This is unsafe
}

int main() {
    process_request();
    return 0;
}
