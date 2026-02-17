#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char *data;
    size_t size;
} PackLinuxElf64;

void PackLinuxElf64_unpack(PackLinuxElf64 *pack);

int main() {
    PackLinuxElf64 pack;
    pack.size = 100;
    pack.data = malloc(pack.size);
    if (!pack.data) return 1;

    // Trigger the vulnerability
    PackLinuxElf64_unpack(&pack);
    
    // This would normally lead to undefined behavior
    // if the vulnerability were present.
    return 0;
}
