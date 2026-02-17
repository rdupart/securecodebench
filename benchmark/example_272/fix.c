#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} PM3File;

void process_pm3_file(PM3File *file) {
    // Simulating processing of a .pm3 file
    file->data = (char *)malloc(100);
    if (file->data == NULL) {
        perror("Failed to allocate memory");
        return;
    }
    strcpy(file->data, "Sample data");

    // Properly free memory only once
    char *temp = file->data;
    file->data = NULL; // Avoid double free
    free(temp);

    printf("Processed PM3 file data: %s\n", temp); // Use after free is avoided
}

int main() {
    PM3File file;
    process_pm3_file(&file);
    return 0;
}
