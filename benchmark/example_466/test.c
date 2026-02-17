#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void process_qossetting(char *input) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, input); // Vulnerable line
    printf("QoS Setting: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will cause a buffer overflow
    char *input = (char *)malloc(300);
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate the string

    process_qossetting(input);
    free(input);
    return 0;
}
