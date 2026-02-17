#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_input(const char *input) {
    char buffer[10];
    // Fixed: Check for zero byte and limit input size
    if (input[0] == '\0' || strlen(input) >= sizeof(buffer)) {
        fprintf(stderr, "Invalid input\n");
        return;
    }
    strcpy(buffer, input);
    printf("Processed input: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_input(argv[1]);
    return EXIT_SUCCESS;
}
