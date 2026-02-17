#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(char *url);

int main() {
    char *malicious_url = malloc(256);
    strcpy(malicious_url, "http://example.com/malicious");

    // Triggering the vulnerability
    process_request(malicious_url);
    process_request(malicious_url); // Second call leads to double free

    free(malicious_url); // Clean up
    return 0;
}
