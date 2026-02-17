#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MB_FAILURE(pos, len) printf("Failure at position %d\n", pos)

static inline int process_numeric_entity(const char **buf, unsigned *code_point) {
    int hexadecimal = 0; // Assume this is set based on input
    if (hexadecimal && (**buf != '\0')) {
        (*buf)++;
    }

    if ((hexadecimal && !isxdigit(**buf))) {
        return -1; // Invalid code
    }

    // Vulnerable code simulation
    unsigned int this_char;
    unsigned char str[4] = {0xF0, 0x9F, 0x92, 0x96}; // Example UTF-8 sequence
    int pos = 0;
    unsigned char c = str[pos];

    this_char = ((c & 0x07) << 18) | ((str[pos + 1] & 0x3f) << 12) | 
                 ((str[pos + 2] & 0x3f) << 6) | (str[pos + 3] & 0x3f);
    
    if (this_char < 0x10000 || this_char > 0x10FFFF) {
        MB_FAILURE(pos, 4);
    }

    return 0; // Success
}

int main() {
    const char *buf = "#1234";
    unsigned code_point;
    int result = process_numeric_entity(&buf, &code_point);
    if (result == 0) {
        printf("Entity processed successfully.\n");
    } else {
        printf("Entity processing failed.\n");
    }
    return 0;
}
