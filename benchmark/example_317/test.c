#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct gfs2_dirent {
    struct gfs2_dirent *next;
    unsigned int inum;
    char name[];
};

struct gfs2_inode {
    struct gfs2_dirent *i_dir;
};

void trigger_vulnerability(struct gfs2_inode *inode) {
    // Simulate renaming which may trigger the vulnerability
    gfs2_rename(inode, inode);
}

int main() {
    struct gfs2_inode *inode = malloc(sizeof(struct gfs2_inode));
    inode->i_dir = NULL; // Set up a scenario that could lead to NULL dereference

    trigger_vulnerability(inode); // This may cause a NULL pointer dereference

    free(inode);
    return 0;
}
