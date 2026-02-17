#include <stdio.h>

int main() {
    unsigned char buffer[] = {0x00, 0x05}; // Size byte is 5, but no data follows
    MpegtsSection *section = gst_mpegts_section_new(buffer, sizeof(buffer));

    if (section == NULL) {
        printf("Section creation failed as expected due to insufficient buffer size.\n");
    } else {
        printf("Unexpectedly created section with size: %zu\n", section->size);
        gst_mpegts_section_free(section);
    }

    return 0;
}
