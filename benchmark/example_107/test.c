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

void handle_mpeg4_data(char *input) {
    MPEG4Frame *frame = malloc(sizeof(MPEG4Frame));
    frame->data = malloc(256);
    strncpy(frame->data, input, 255);
    frame->data[255] = '\0';

    // Free the frame, simulating a use-after-free vulnerability
    free_frame(frame);

    // Attempt to access freed memory
    process_frame(frame); // This should trigger undefined behavior
}

int main() {
    char *mpeg4_data = "Sample MPEG-4 data";
    handle_mpeg4_data(mpeg4_data);
    return 0;
}
