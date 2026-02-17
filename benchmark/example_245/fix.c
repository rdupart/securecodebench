#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_rtf(const char *rtf_data, size_t length) {
    if (length > 256) {
        fprintf(stderr, "RTF data too large\n");
        return;
    }
    char buffer[256];
    strncpy(buffer, rtf_data, length);
    buffer[length] = '\0'; // Ensure null-termination
    printf("Processed RTF: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <rtf_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *rtf_data = malloc(length + 1);
    fread(rtf_data, 1, length, file);
    rtf_data[length] = '\0'; // Null-terminate the string

    fclose(file);
    process_rtf(rtf_data, length);
    free(rtf_data);
    return 0;
}
