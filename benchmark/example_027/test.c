#include <stdio.h>

void map_grant_ref(struct grant_map *gmap, unsigned int index);

int main() {
    struct grant_map gmap;
    // Triggering the vulnerability by passing an out-of-bounds index
    map_grant_ref(&gmap, 1024); // This should cause a buffer overflow
    return 0;
}
