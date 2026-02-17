#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t length;
} BitField;

void processBitField(BitField *bitField) {
    if (bitField->length > 8) {
        unsigned char value = bitField->data[bitField->length]; // Vulnerability
        printf("BitField value: %u\n", value);
    }
}

int main() {
    BitField bf;
    bf.length = 10; // Simulate a crafted ASN.1 Bit Field
    bf.data = (unsigned char *)malloc(bf.length);
    memset(bf.data, 0, bf.length);
    
    // Trigger the vulnerability
    processBitField(&bf);
    
    free(bf.data);
    return 0;
}
