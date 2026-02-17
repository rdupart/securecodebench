#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void certificate_check(const char *serial_number, size_t length) {
    // Vulnerable code: potential integer underflow if length is 0
    size_t required_length = length - 1; // This can underflow
    char *buffer = malloc(required_length);
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulate processing of the serial number
    strncpy(buffer, serial_number, required_length);
    buffer[required_length] = '\0'; // Null-terminate
    printf("Processed serial number: %s\n", buffer);
    
    free(buffer);
}

int main() {
    const char *serial = "1234567890";
    certificate_check(serial, strlen(serial)); // Normal case
    certificate_check(serial, 0); // This will trigger the vulnerability
    return 0;
}
