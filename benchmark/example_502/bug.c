#include <linux/slab.h>
#include <linux/mutex.h>

struct bus_context {
    struct mutex lock;
    int *data;
};

void msm_bus_floor_vote_context(struct bus_context *ctx) {
    mutex_lock(&ctx->lock);

    if (ctx->data) {
        kfree(ctx->data);
        ctx->data = NULL;
    }

    // Simulate a race condition by allowing another thread to access ctx
    // before the mutex is unlocked.
    // This could happen in a real driver scenario.
    mutex_unlock(&ctx->lock);
    // Another thread could call this function and free ctx->data again.
    // This leads to a double free vulnerability.

    mutex_lock(&ctx->lock);
    // Potentially unsafe operation
    ctx->data = kmalloc(sizeof(int), GFP_KERNEL);
    mutex_unlock(&ctx->lock);
}
