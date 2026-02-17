#include <stdio.h>
#include <stdint.h>

void parseMP4Atom(uint32_t atomSize);

int main() {
    uint32_t atomSize = 4; // This should trigger the vulnerability
    parseMP4Atom(atomSize);
    return 0;
}
