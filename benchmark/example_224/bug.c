#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void read_audio_data(int length) {
    char buffer[BUFFER_SIZE];

    // Simulating reading audio data into the buffer
    if (length > BUFFER_SIZE) {
        // Vulnerability: potential buffer overflow
        memcpy(buffer, "AudioData", length);
    } else {
        memcpy(buffer, "AudioData", length);
    }

    printf("Audio data read: %s\n", buffer);
}

int main() {
    int length = 300; // Simulating an overflow condition
    read_audio_data(length);
    return 0;
}
