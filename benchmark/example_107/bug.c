#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} MPEG4Frame;

void process_frame(MPEG4Frame *frame) {
    // Simulating processing of a frame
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

    // Use the frame after it has been freed
    process_frame(frame); // Vulnerable use-after-free
}

int main() {
    char *mpeg4_data = "Sample MPEG-4 data";
    handle_mpeg4_data(mpeg4_data);
    return 0;
}
