#include <stdio.h>
#include <stdlib.h>

void process_template(const char *template) {
    // Fixed code: using a safe format string
    printf("%s", template);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <template>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_template(argv[1]);
    return EXIT_SUCCESS;
}
