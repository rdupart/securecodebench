#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void log_message(const char *message) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, message); // Vulnerable line
    printf("Log: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will trigger the overflow
    char *long_message = malloc(300);
    memset(long_message, 'A', 299);
    long_message[299] = '\0'; // Null-terminate the string

    log_message(long_message);
    free(long_message);
    return 0;
}
