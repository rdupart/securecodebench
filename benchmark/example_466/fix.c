#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void process_qossetting(char *input) {
    char buffer[BUFFER_SIZE];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
    printf("QoS Setting: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <QoS setting>\n", argv[0]);
        return 1;
    }
    process_qossetting(argv[1]);
    return 0;
}
