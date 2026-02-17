#include <linux/fs.h>
#include <linux/btrfs.h>
#include <linux/slab.h>

struct shiftfs_file {
    struct file *lower_file;
};

int shiftfs_btrfs_ioctl_fd_replace(struct shiftfs_file *sfile, int new_fd) {
    struct file *lower_file = sfile->lower_file;
    
    // Fix: Take an additional reference to lower_file before using it
    get_file(lower_file);
    
    int ret = btrfs_ioctl_fd_replace(lower_file, new_fd);
    
    if (ret < 0) {
        fput(lower_file); // Release the reference if ioctl fails
        return ret;
    }
    
    // Now we safely release the reference after the fd is replaced
    fput(lower_file);
    return 0;
}
