#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define Z_STRVAL_P(data) ((data)->str)
#define Z_STRLEN_P(data) ((data)->len)

typedef struct {
    char *str;
    size_t len;
} zval;

char* php_base64_decode(const char *input, size_t length, size_t *new_len) {
    // Simulated base64 decode function (vulnerable to NULL dereference)
    if (length == 0) return NULL; // Simulate invalid input leading to NULL
    *new_len = length; // For simplicity, assume decoded length is the same
    return strdup(input); // Simulate successful decode
}

void vulnerable_function(zval *ent1) {
    size_t new_len;
    char *new_str;

    new_str = php_base64_decode(Z_STRVAL_P(ent1), Z_STRLEN_P(ent1));
    STR_FREE(Z_STRVAL_P(ent1));
    Z_STRVAL_P(ent1) = new_str;
    Z_STRLEN_P(ent1) = new_len;
}

int main() {
    zval ent1 = { .str = strdup("invalid_base64"), .len = strlen("invalid_base64") };
    vulnerable_function(&ent1); // This may cause a crash due to NULL dereference
    return 0;
}
