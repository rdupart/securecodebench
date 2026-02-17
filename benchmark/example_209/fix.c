#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void log_message(const char *message) {
    char buffer[BUFFER_SIZE];
    // Use snprintf to prevent buffer overflow
    snprintf(buffer, BUFFER_SIZE, "%s", message);
    printf("Log: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        return 1;
    }
    log_message(argv[1]);
    return 0;
}
