#include <stdio.h>
#include <string.h>

#define MAX_ENTRIES 1024

struct hyprlofs_entry {
    char name[256];
};

struct hyprlofs_ioctl {
    struct hyprlofs_entry entries[MAX_ENTRIES];
    int count;
};

int hyprlofs_ioctl(int fd, unsigned long request, struct hyprlofs_ioctl *arg);

int main() {
    struct hyprlofs_ioctl ioctl_data;
    ioctl_data.count = MAX_ENTRIES + 1; // Exceeding the limit
    memset(ioctl_data.entries, 0, sizeof(ioctl_data.entries));
    
    // Attempt to trigger the vulnerability
    int result = hyprlofs_ioctl(0, 0x12345678, &ioctl_data);
    printf("Result: %d\n", result); // Expect -1 for overflow prevention
    return 0;
}
