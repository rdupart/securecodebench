#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} PM3File;

void process_pm3_file(PM3File *file) {
    // Simulating processing of a .pm3 file
    file->data = (char *)malloc(100);
    strcpy(file->data, "Sample data");

    // Vulnerable code: double free
    free(file->data);
    free(file->data); // This line causes a double free vulnerability

    printf("Processed PM3 file data: %s\n", file->data); // Use after free
}

int main() {
    PM3File file;
    process_pm3_file(&file);
    return 0;
}
