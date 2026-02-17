#include <stdio.h>
#include <stdlib.h>

struct queue {
    void *root_blkg;
    struct {
        void *blkg;
    } root_rl;
};

void blkg_free(void *blkg) {
    free(blkg);
}

void *blkg_create(int preload) {
    return malloc(sizeof(void *)); // Simulate allocation
}

#define IS_ERR(ptr) ((ptr) == NULL)
#define PTR_ERR(ptr) (-1)

void blkcg_init_queue(struct queue *q, int preloaded) {
    void *new_blkg = blkg_create(preloaded);
    void *blkg = new_blkg;

    if (preloaded)
        // Simulate ending preload
        printf("Preload ended\n");

    if (IS_ERR(blkg)) {
        blkg_free(new_blkg);
        return;
    }

    q->root_blkg = blkg;
    q->root_rl.blkg = blkg;
}
