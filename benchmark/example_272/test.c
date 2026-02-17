#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} PM3File;

void process_pm3_file(PM3File *file) {
    file->data = (char *)malloc(100);
    strcpy(file->data, "Sample data");
    free(file->data);
    free(file->data); // Triggering double free
}

int main() {
    PM3File file;
    process_pm3_file(&file); // This should trigger the vulnerability
    return 0;
}
