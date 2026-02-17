#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_image(const char *input) {
    char buffer[256];
    // Vulnerable to buffer overflow if input is larger than buffer size
    strcpy(buffer, input);
    printf("Processed image: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_data>\n", argv[0]);
        return 1;
    }
    process_image(argv[1]);
    return 0;
}
