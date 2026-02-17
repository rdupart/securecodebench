#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define HYPRLOFS_ADD_ENTRIES 0x12345678
#define MAX_PATH_LENGTH 256

struct hyprlofs_entry {
    char path[MAX_PATH_LENGTH];
};

int hyprlofs_ioctl(int fd, unsigned long cmd, struct hyprlofs_entry *entry) {
    if (cmd == HYPRLOFS_ADD_ENTRIES) {
        // Vulnerable code: does not check the length of the input path
        char buffer[MAX_PATH_LENGTH];
        strcpy(buffer, entry->path); // Potential buffer overflow
        printf("Added entry: %s\n", buffer);
        return 0;
    }
    return -1;
}

int main() {
    struct hyprlofs_entry entry;
    // Simulating an attacker input
    memset(entry.path, 'A', sizeof(entry.path) + 10); // Overflow
    entry.path[sizeof(entry.path) - 1] = '\0'; // Null-terminate
    hyprlofs_ioctl(0, HYPRLOFS_ADD_ENTRIES, &entry);
    return 0;
}
