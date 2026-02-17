#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE_PATH "/dev/my_device"
#define IOCTL_CMD 0x8000E038

int main() {
    int fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    // Trigger the IOCTL command
    int result = ioctl(fd, IOCTL_CMD);
    if (result < 0) {
        perror("IOCTL failed");
    } else {
        printf("IOCTL returned: %d\n", result);
    }

    close(fd);
    return 0;
}
