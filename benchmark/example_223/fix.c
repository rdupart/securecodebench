#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_audio_effects(char *input, size_t length) {
    char buffer[256];
    // Fixed: added bounds checking on input length
    if (length >= sizeof(buffer)) {
        fprintf(stderr, "Input too long!\n");
        return;
    }
    memcpy(buffer, input, length);
    buffer[length] = '\0'; // Null-terminate buffer
    printf("Processed audio effects: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    process_audio_effects(argv[1], strlen(argv[1]));
    return 0;
}
