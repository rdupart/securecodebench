#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

void read_audio_data(int length) {
    char buffer[BUFFER_SIZE];

    // Ensure length does not exceed BUFFER_SIZE
    if (length > BUFFER_SIZE) {
        length = BUFFER_SIZE; // Prevent buffer overflow
    }

    memcpy(buffer, "AudioData", length);
    buffer[length] = '\0'; // Null-terminate the string

    printf("Audio data read: %s\n", buffer);
}

int main() {
    int length = 300; // Simulating an overflow condition
    read_audio_data(length);
    return 0;
}
