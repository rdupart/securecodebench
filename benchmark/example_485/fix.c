#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>

#define HYPRLOFS_ADD_ENTRIES 1001
#define MAX_PATH_LEN 256

struct hyprlofs_add_entries {
    char path[MAX_PATH_LEN];
    int entry_count;
};

int ioctl_add_entries(int fd, struct hyprlofs_add_entries *entries) {
    if (entries->entry_count < 0) {
        return -1; // Invalid entry count
    }
    // Prevent buffer overflow by using strncpy
    char buffer[MAX_PATH_LEN];
    strncpy(buffer, entries->path, MAX_PATH_LEN - 1);
    buffer[MAX_PATH_LEN - 1] = '\0'; // Ensure null termination
    // Process the entries...
    return 0;
}

int main() {
    struct hyprlofs_add_entries entries;
    strcpy(entries.path, "A very long path that exceeds the buffer size..."); // Simulated overflow
    entries.entry_count = 1;

    ioctl_add_entries(0, &entries);
    return 0;
}
