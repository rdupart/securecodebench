#include <stdio.h>

void drm_mode_dirtyfb_ioctl(int num_clips);

int main() {
    // Triggering the vulnerability with a large number of clips
    drm_mode_dirtyfb_ioctl(300); // This should be capped in the fixed version
    return 0;
}
