#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void trigger_vulnerability() {
    // Simulate the creation of a shiftfs_file
    struct shiftfs_file *sfile = malloc(sizeof(struct shiftfs_file));
    sfile->lower_file = fopen("testfile.txt", "r");
    
    // Simulate the ioctl call that leads to the vulnerability
    shiftfs_btrfs_ioctl_fd_replace(sfile, 1);
    
    // Clean up
    free(sfile);
}

int main() {
    trigger_vulnerability();
    return 0;
}
