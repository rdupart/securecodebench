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

    // Vulnerable: does not check if buffer_size is sufficient
    section->size = buffer[1]; // Assume the second byte indicates size
    section->data = malloc(section->size);
    
    if (section->size > buffer_size) {
        // Out-of-bounds read occurs here
        memcpy(section->data, buffer + 2, section->size);
    }

    return section;
}

void gst_mpegts_section_free(MpegtsSection *section) {
    free(section->data);
    free(section);
}
