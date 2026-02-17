#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

void process_diameter_request(char *request);

int main() {
    char request[MAX_LENGTH + 20]; // Buffer for a potentially malicious request
    memset(request, 'A', sizeof(request) - 1);
    request[sizeof(request) - 1] = '\0'; // Null-terminate

    // This should trigger the vulnerability
    process_diameter_request(request);
    return 0;
}
