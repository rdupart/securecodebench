#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length);

int main() {
    // Simulating crafted MPEG-4 data
    char *crafted_data = (char *)malloc(2048);
    memset(crafted_data, 'A', 2048);
    process_mpeg4_data(crafted_data, 2048); // Triggering the vulnerability
    free(crafted_data);
    return 0;
}
