#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define OVERFLOW_REQUEST "GET / HTTP/1.1\r\nHost: example.com\r\nContent-Length: 300\r\n\r\n" // 300 bytes

int main() {
    char *request = OVERFLOW_REQUEST;
    char *argv[] = {"vulnerable_program", request, NULL};
    
    // Simulate command-line argument passing
    handle_request(request);
    return 0;
}
