#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length);

int main() {
    char *data = (char *)malloc(1024);
    memset(data, 'A', 1024); // Fill with 'A's
    process_mpeg4_data(data, 1024); // Trigger vulnerability
    free(data);
    return 0;
}
