#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} MPEG4Frame;

void process_frame(MPEG4Frame *frame) {
    printf("Processing frame data: %s\n", frame->data);
}

void free_frame(MPEG4Frame *frame) {
    free(frame->data);
    free(frame);
}

void handle_mpeg4_data(const char *input) {
    MPEG4Frame *frame = malloc(sizeof(MPEG4Frame));
    frame->data = malloc(strlen(input) + 1);
    strcpy(frame->data, input);

    // Process the frame before freeing it
    process_frame(frame);
    
    // Now safely free the frame
    free_frame(frame);
}

int main() {
    handle_mpeg4_data("Sample MPEG-4 Data");
    return 0;
}
