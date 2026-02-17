#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} MPEG4Data;

void processMPEG4Data(MPEG4Data *mData) {
    if (mData->data) {
        printf("Processing data: %s\n", mData->data);
        free(mData->data); // Use-after-free vulnerability here
    }
}

int main() {
    MPEG4Data *mData = (MPEG4Data *)malloc(sizeof(MPEG4Data));
    mData->data = (char *)malloc(100);
    strcpy(mData->data, "Sample MPEG-4 data");

    // Simulate processing
    processMPEG4Data(mData);

    // Use-after-free occurs if we try to access mData->data again
    printf("Data after free: %s\n", mData->data); // Vulnerable access

    free(mData); // Freeing the struct itself
    return 0;
}
