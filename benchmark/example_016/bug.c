#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_form_data(const char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow if input is larger than buffer size
    strcpy(buffer, input);
    printf("Processed data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <form_data>\n", argv[0]);
        return 1;
    }
    process_form_data(argv[1]);
    return 0;
}
