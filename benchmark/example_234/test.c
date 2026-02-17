#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define DEVICE_PATH "/dev/audio_effects"
#define MAX_COMMANDS 10

struct audio_effects_cmd {
    int command_id;
    char data[256];
};

struct audio_effects_ioctl {
    int num_commands;
    struct audio_effects_cmd commands[MAX_COMMANDS];
};

int main() {
    int fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    struct audio_effects_ioctl ioctl_data;
    ioctl_data.num_commands = 15; // Exceeds MAX_COMMANDS
    memset(ioctl_data.commands, 0, sizeof(ioctl_data.commands));

    if (ioctl(fd, 0, &ioctl_data) < 0) {
        perror("Ioctl failed");
    }

    close(fd);
    return 0;
}
