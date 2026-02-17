#include <linux/slab.h>
#include <linux/mutex.h>

struct bus_context {
    struct mutex lock;
    int *data;
};

void msm_bus_floor_vote_context(struct bus_context *ctx) {
    mutex_lock(&ctx->lock);

    if (ctx->data) {
        int *temp = ctx->data; // Store reference to data
        ctx->data = NULL; // Prevent double free
        mutex_unlock(&ctx->lock);
        kfree(temp); // Free outside of the lock
        return; // Exit after freeing
    }

    mutex_unlock(&ctx->lock);
    mutex_lock(&ctx->lock);
    ctx->data = kmalloc(sizeof(int), GFP_KERNEL);
    mutex_unlock(&ctx->lock);
}
