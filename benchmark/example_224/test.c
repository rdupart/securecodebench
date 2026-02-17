#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void read_audio_data(int length) {
    char buffer[BUFFER_SIZE];

    if (length > BUFFER_SIZE) {
        memcpy(buffer, "AudioData", length);
    } else {
        memcpy(buffer, "AudioData", length);
    }

    printf("Audio data read: %s\n", buffer);
}

int main() {
    int length = 300; // This should trigger the vulnerability
    read_audio_data(length);
    return 0;
}
