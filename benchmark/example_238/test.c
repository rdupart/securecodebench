#include <stdio.h>
#include <stdlib.h>

void gst_h264_parse_set_caps(const char *caps);

int main() {
    const char *empty_caps = ""; // This should trigger the vulnerability
    gst_h264_parse_set_caps(empty_caps);
    return 0;
}
