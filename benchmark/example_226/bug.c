#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEASUREMENT_REQUEST_SIZE 256

void parse_measurement_request(unsigned char *data, size_t length) {
    if (length > MAX_MEASUREMENT_REQUEST_SIZE) {
        // Vulnerability: buffer overflow occurs here
        unsigned char buffer[MAX_MEASUREMENT_REQUEST_SIZE];
        memcpy(buffer, data, length); // Unsafe copy
        printf("Parsed measurement request: %s\n", buffer);
    } else {
        printf("Measurement request too short: %zu\n", length);
    }
}

int main() {
    unsigned char request_data[300]; // Simulate oversized data
    memset(request_data, 'A', sizeof(request_data));
    parse_measurement_request(request_data, sizeof(request_data));
    return 0;
}
