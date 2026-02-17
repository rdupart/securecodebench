#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} MPEG4Data;

void processMPEG4Data(MPEG4Data *mData) {
    if (mData->data) {
        printf("Processing data: %s\n", mData->data);
        free(mData->data);
        mData->data = NULL; // Prevent use-after-free
    }
}

int main() {
    MPEG4Data *mData = (MPEG4Data *)malloc(sizeof(MPEG4Data));
    mData->data = (char *)malloc(100);
    strcpy(mData->data, "Sample MPEG-4 data");

    // Simulate processing
    processMPEG4Data(mData);

    // Safe access after free
    if (mData->data) {
        printf("Data after free: %s\n", mData->data); // Safe access
    } else {
        printf("Data has been freed.\n");
    }

    free(mData);
    return 0;
}
