#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} MPEG4Frame;

void process_frame(MPEG4Frame *frame) {
    // Simulate processing of the frame
    printf("Processing frame data: %s\n", frame->data);
}

void free_frame(MPEG4Frame *frame) {
    free(frame->data);
    free(frame);
}

void handle_mpeg4_data(const char *input) {
    MPEG4Frame *frame = malloc(sizeof(MPEG4Frame));
    frame->data = malloc(256);
    strncpy(frame->data, input, 255);
    frame->data[255] = '\0'; // Null-terminate

    // Free the frame, simulating a use-after-free scenario
    free_frame(frame);

    // Attempt to use the frame after it has been freed
    process_frame(frame); // This should trigger undefined behavior
}

int main() {
    handle_mpeg4_data("Sample MPEG-4 data");
    return 0;
}
