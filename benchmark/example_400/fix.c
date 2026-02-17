#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void certificate_check(const char *serial_number, size_t length) {
    if (length == 0) {
        fprintf(stderr, "Invalid length: cannot be zero\n");
        return; // Prevent underflow
    }
    
    size_t required_length = length - 1;
    char *buffer = malloc(required_length);
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    strncpy(buffer, serial_number, required_length);
    buffer[required_length] = '\0'; // Null-terminate
    printf("Processed serial number: %s\n", buffer);
    
    free(buffer);
}

int main() {
    const char *serial = "1234567890";
    certificate_check(serial, strlen(serial)); // Normal case
    certificate_check(serial, 0); // Now safely handled
    return 0;
}
