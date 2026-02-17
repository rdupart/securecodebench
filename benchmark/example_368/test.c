#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void packet_hexdump(const char *data, size_t len);

int main() {
    char *corrupted_data = malloc(10);
    strcpy(corrupted_data, "123456789"); // 9 bytes
    packet_hexdump(corrupted_data, 20); // Triggering the vulnerability
    free(corrupted_data);
    return 0;
}
