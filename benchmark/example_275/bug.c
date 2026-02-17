#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char *data;
    size_t size;
} PackLinuxElf64;

void PackLinuxElf64_unpack(PackLinuxElf64 *pack) {
    if (!pack || !pack->data) return;

    // Simulate unpacking process
    char *temp = malloc(pack->size);
    if (!temp) return;

    // Double free vulnerability
    free(pack->data); // First free
    pack->data = temp; // Assign new data
    free(pack->data); // Second free (vulnerability)
}

int main() {
    PackLinuxElf64 pack;
    pack.size = 100;
    pack.data = malloc(pack.size);
    if (!pack.data) return 1;

    PackLinuxElf64_unpack(&pack);
    return 0;
}
