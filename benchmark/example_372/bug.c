#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYS 10

const char* key_types[MAX_KEYS] = {
    "int",
    "string",
    "float",
    "bool",
    "list",
    "map",
    "set",
    "tuple",
    "none",
    "object"
};

void xrow_header_decode(int key_index) {
    if (key_index < 0 || key_index >= MAX_KEYS) {
        // Out-of-bounds access vulnerability
        printf("Key type: %s\n", key_types[key_index]);
    } else {
        printf("Key type: %s\n", key_types[key_index]);
    }
}

int main() {
    xrow_header_decode(12); // This will cause an out-of-bounds access
    return 0;
}
