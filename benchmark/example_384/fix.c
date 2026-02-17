#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

void fixed_encode(const unsigned char *input, size_t input_len) {
    // Calculate output length safely
    size_t output_len = (input_len + 2) / 3 * 4;
    
    // Check for potential overflow
    if (output_len < input_len) {
        fprintf(stderr, "Input length too large, potential overflow detected\n");
        return;
    }

    unsigned char *output = malloc(output_len);
    if (!output) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    EVP_EncodeUpdate(NULL, output, &output_len, input, input_len);
    free(output);
}

int main() {
    const char *data = "This is a test string for encoding.";
    size_t data_len = strlen(data);
    fixed_encode((unsigned char *)data, data_len);
    return 0;
}
