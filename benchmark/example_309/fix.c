#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    char *psz_text;
} MP4_Box_data_string_t;

typedef struct {
    size_t i_size;
    MP4_Box_data_string_t data;
} MP4_Box_t;

void MP4_READBOX_EXIT(int ret) {
    exit(ret);
}

void MP4_READBOX_ENTER(MP4_Box_data_string_t box) {
    // Placeholder for entering box reading
}

void fixed_function(MP4_Box_t *p_box) {
    MP4_READBOX_ENTER(p_box->data);

    if (p_box->i_size < 8 || p_box->i_size > SIZE_MAX) {
        MP4_READBOX_EXIT(0);
    }

    p_box->data.p_string.psz_text = malloc(p_box->i_size + 1 - 8); // +\0, -name, -size
    if (p_box->data.p_string.psz_text == NULL) {
        MP4_READBOX_EXIT(0);
    }
}
