#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>

#define HYPRLOFS_ADD_ENTRIES 0x1
#define MAX_ENTRIES 1024

struct hyprlofs_entry {
    uint32_t length;
    char name[256];
};

struct hyprlofs_ioctl {
    uint32_t num_entries;
    struct hyprlofs_entry entries[MAX_ENTRIES];
};

int hyprlofs_ioctl(int cmd, struct hyprlofs_ioctl *arg) {
    if (cmd != HYPRLOFS_ADD_ENTRIES) {
        return -EINVAL;
    }

    // Fixed: Check for potential overflow before multiplication
    if (arg->num_entries > (UINT32_MAX / sizeof(struct hyprlofs_entry))) {
        return -EINVAL; // Prevent overflow
    }

    uint32_t total_size = arg->num_entries * sizeof(struct hyprlofs_entry);

    // Process entries safely
    for (uint32_t i = 0; i < arg->num_entries; i++) {
        printf("Adding entry: %s\n", arg->entries[i].name);
    }

    return 0;
}
