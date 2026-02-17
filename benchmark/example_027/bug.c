#include <linux/slab.h>
#include <linux/mm.h>
#include <linux/module.h>

#define MAX_GRANT_REF 1024

struct grant_map {
    unsigned long refs[MAX_GRANT_REF];
};

void map_grant_ref(struct grant_map *gmap, unsigned int index) {
    if (index >= MAX_GRANT_REF) {
        // Vulnerability: Buffer overflow if index is out of bounds
        gmap->refs[index] = 1; // Writing beyond the allocated array
    }
}

MODULE_LICENSE("GPL");
