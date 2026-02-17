#include <stdio.h>
#include <string.h>

void vulnerable_encode(const unsigned char *input, size_t input_len);

int main() {
    // Create a large input to trigger the integer overflow
    char large_data[SIZE_MAX / 2]; // This will create a very large input
    memset(large_data, 'A', sizeof(large_data) - 1);
    large_data[sizeof(large_data) - 1] = '\0'; // Null-terminate

    vulnerable_encode((unsigned char *)large_data, sizeof(large_data) - 1);
    return 0;
}
