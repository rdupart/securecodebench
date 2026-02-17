#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>
#include <unistd.h>

#define DEVICE_PATH "/dev/my_device"
#define IOCTL_SET_BUFFER _IOW('k', 1, char*)

int main() {
    int fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    char large_buffer[512] = "This is a test buffer that exceeds the size limit.";
    if (ioctl(fd, IOCTL_SET_BUFFER, large_buffer) < 0) {
        perror("IOCTL failed");
    }

    close(fd);
    return 0;
}
