#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

void vulnerable_encode(const unsigned char *input, size_t input_len) {
    size_t output_len = (input_len + 2) / 3 * 4; // Base64 encoding size
    unsigned char *output = malloc(output_len);
    if (!output) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Simulating the integer overflow vulnerability
    if (output_len < input_len) { // This check is incorrect and leads to overflow
        // This can cause a heap corruption if input_len is large
        EVP_EncodeUpdate(NULL, output, &output_len, input, input_len);
    }

    free(output);
}

int main() {
    const char *data = "This is a test string for encoding.";
    size_t data_len = strlen(data);
    vulnerable_encode((unsigned char *)data, data_len);
    return 0;
}
