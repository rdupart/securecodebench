#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>

#define HYPRLOFS_ADD_ENTRIES 0x12345678
#define MAX_ENTRIES 1024

struct hyprlofs_entry {
    char name[256];
};

struct hyprlofs_ioctl {
    struct hyprlofs_entry entries[MAX_ENTRIES];
    int count;
};

int hyprlofs_ioctl(int fd, unsigned long request, struct hyprlofs_ioctl *arg) {
    if (request == HYPRLOFS_ADD_ENTRIES) {
        // Vulnerable to buffer overflow if count exceeds MAX_ENTRIES
        char nm[256];
        for (int i = 0; i < arg->count; i++) {
            if (i >= MAX_ENTRIES) {
                return -1; // Out of bounds check
            }
            strcpy(nm, arg->entries[i].name); // Potential buffer overflow
            // Process entry...
        }
    }
    return 0;
}
