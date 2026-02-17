#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_onreadystatechange(int state) {
    // Allocate a buffer with a size that can safely hold the data
    char *buffer = malloc(20); // Increased buffer size
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    if (state == 4) { // readyState 4 means request finished
        strncpy(buffer, "data", 19); // Use strncpy to prevent overflow
        buffer[19] = '\0'; // Ensure null termination
        printf("Buffer content: %s\n", buffer);
    }
    free(buffer);
}

int main() {
    for (int i = 0; i < 5; i++) {
        handle_onreadystatechange(4); // Trigger state change
    }
    return 0;
}
