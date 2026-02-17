#include <stdio.h>
#include <stdlib.h>

void process_data(const unsigned char *directory, size_t entry, size_t length);

int main() {
    unsigned char data[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    size_t entry = 1;  // Example entry that may cause out-of-bounds access
    process_data(data, entry, sizeof(data));
    return 0;
}
