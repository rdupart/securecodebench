#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char input[300];
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate
    process_audio_effects(input, strlen(input));
    return 0;
}
