#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint32_t size;
    uint32_t type;
} MP4Atom;

void parseMP4Atom(uint32_t atomSize) {
    if (atomSize < 8) {
        // Prevent underflow by ensuring we do not allocate negative size
        fprintf(stderr, "Invalid atom size: %u\n", atomSize);
        return;
    }
    MP4Atom *atom = (MP4Atom *)malloc(atomSize - 8);
    if (atom) {
        atom->size = atomSize;
        atom->type = 0; // Example type
        printf("Parsed atom of size: %u\n", atom->size);
        free(atom);
    }
}

int main() {
    uint32_t atomSize = 4; // Simulate a small size that would have caused underflow
    parseMP4Atom(atomSize);
    return 0;
}
