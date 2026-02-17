#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
} MpegtsSection;

MpegtsSection* gst_mpegts_section_new(unsigned char *buffer, size_t buffer_size) {
    MpegtsSection *section = malloc(sizeof(MpegtsSection));
    if (!section) return NULL;

    // Check if buffer size is sufficient
    if (buffer_size < 2) {
        free(section);
        return NULL; // Not enough data to read size
    }

    section->size = buffer[1]; // Assume the second byte indicates size

    // Validate the size before allocation
    if (section->size + 2 > buffer_size) {
        free(section);
        return NULL; // Prevent out-of-bounds read
    }

    section->data = malloc(section->size);
    if (!section->data) {
        free(section);
        return NULL; // Handle allocation failure
    }

    memcpy(section->data, buffer + 2, section->size);
    return section;
}

void gst_mpegts_section_free(MpegtsSection *section) {
    free(section->data);
    free(section);
}
