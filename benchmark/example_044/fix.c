#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void DecodeAudioData(const char *wavData, size_t wavSize) {
    if (wavSize < 44) {
        // WAV header is at least 44 bytes
        return;
    }

    // Read audio data size from the WAV header
    unsigned int audioDataSize = *(unsigned int *)(wavData + 40);
    if (audioDataSize + 44 > wavSize) {
        // Prevent out-of-bounds read
        printf("Audio data size exceeds WAV size\n");
        return;
    }

    // Allocate buffer for audio data
    char *audioBuffer = (char *)malloc(audioDataSize);
    if (!audioBuffer) {
        return; // Memory allocation failure
    }

    // Copy audio data safely
    if (audioDataSize <= wavSize - 44) {
        memcpy(audioBuffer, wavData + 44, audioDataSize);
    } else {
        // Handle the case where audio data is larger than available
        printf("Audio data size is invalid\n");
        free(audioBuffer);
        return;
    }

    // Process audio data...
    
    free(audioBuffer);
}

int main() {
    // Simulated WAV data
    char wavData[50] = {0}; // Example WAV data
    DecodeAudioData(wavData, sizeof(wavData));
    return 0;
}
