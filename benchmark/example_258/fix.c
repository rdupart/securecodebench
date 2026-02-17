#include <linux/debugfs.h>
#include <linux/slab.h>
#include <linux/module.h>

struct sps_device {
    struct dentry *debugfs_dir;
    char *log_buffer;
};

static void sps_debugfs_remove(struct sps_device *sps) {
    if (sps->debugfs_dir) {
        debugfs_remove(sps->debugfs_dir);
        sps->debugfs_dir = NULL;
    }
}

static void sps_free_log_buffer(struct sps_device *sps) {
    if (sps->log_buffer) { // Check before freeing
        kfree(sps->log_buffer);
        sps->log_buffer = NULL;
    }
}

static int sps_init(struct sps_device *sps) {
    sps->log_buffer = kmalloc(1024, GFP_KERNEL);
    if (!sps->log_buffer)
        return -ENOMEM;

    sps->debugfs_dir = debugfs_create_dir("sps", NULL);
    if (!sps->debugfs_dir) {
        sps_free_log_buffer(sps);
        return -ENOMEM;
    }

    return 0;
}

static void sps_exit(struct sps_device *sps) {
    sps_debugfs_remove(sps);
    sps_free_log_buffer(sps);
}

MODULE_LICENSE("GPL");
