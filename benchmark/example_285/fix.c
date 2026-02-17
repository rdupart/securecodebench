#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void apply_patch(const char *old_file, const char *patch_file) {
    FILE *old_fp = fopen(old_file, "rb");
    FILE *patch_fp = fopen(patch_file, "rb");
    if (!old_fp || !patch_fp) {
        perror("File opening failed");
        return;
    }

    fseek(old_fp, 0, SEEK_END);
    long old_size = ftell(old_fp);
    fseek(old_fp, 0, SEEK_SET);

    // Read the patch size
    unsigned int patch_size;
    fread(&patch_size, sizeof(patch_size), 1, patch_fp);

    // Fixed: Check for signedness and potential overflow
    if (patch_size <= old_size) {
        char *buffer = malloc(patch_size);
        if (buffer == NULL) {
            perror("Memory allocation failed");
            fclose(old_fp);
            fclose(patch_fp);
            return;
        }
        fread(buffer, 1, patch_size, patch_fp);
        // Apply the patch (omitted for brevity)
        free(buffer);
    } else {
        fprintf(stderr, "Patch size exceeds old file size.\n");
    }

    fclose(old_fp);
    fclose(patch_fp);
}

int main() {
    apply_patch("old_file.bin", "patch_file.patch");
    return 0;
}
