#include <stdio.h>
#include <stdlib.h>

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

void vulnerable_function(MP4_Box_t *p_box) {
    if (p_box->i_size < 8) {
        MP4_READBOX_EXIT(0);
    }
    p_box->data.p_string.psz_text = malloc(p_box->i_size + 1 - 8);
}

int main() {
    MP4_Box_t box;
    box.i_size = 5; // This will trigger the vulnerability
    vulnerable_function(&box);
    return 0;
}
