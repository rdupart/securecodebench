#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void packet_hexdump(const char *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("%02x ", (unsigned char)data[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <data>\n", argv[0]);
        return EXIT_FAILURE;
    }
    size_t len = strlen(argv[1]);
    packet_hexdump(argv[1], len + 10); // Vulnerable: reading beyond the allocated buffer
    return EXIT_SUCCESS;
}
