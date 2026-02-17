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

void handle_mpeg4_data(const char *input) {
    MPEG4Frame *frame = malloc(sizeof(MPEG4Frame));
    frame->data = malloc(strlen(input) + 1);
    strcpy(frame->data, input);

    // Free the frame, simulating a use-after-free vulnerability
    free_frame(frame);

    // Use-after-free: accessing frame->data after it has been freed
    printf("Frame data after free: %s\n", frame->data); // Vulnerable line
}

int main() {
    handle_mpeg4_data("Sample MPEG-4 Data");
    return 0;
}
