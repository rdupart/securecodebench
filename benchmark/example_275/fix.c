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

    free(pack->data); // Free old data only once
    pack->data = temp; // Assign new data
}

int main() {
    PackLinuxElf64 pack;
    pack.size = 100;
    pack.data = malloc(pack.size);
    if (!pack.data) return 1;

    PackLinuxElf64_unpack(&pack);
    free(pack.data); // Free the allocated data
    return 0;
}
