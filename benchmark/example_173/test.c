#include <stdio.h>
#include <stdlib.h>

struct file {
    struct {
        size_t length;
    } basename_utf16;
};

struct node {
    struct file *file;
    int mb_len;
};

void vulnerable_function(struct node *np, int parent_len);

int main() {
    struct file f = { .basename_utf16.length = 300 }; // Length exceeds ffmax
    struct node n = { .file = &f, .mb_len = 10 };
    vulnerable_function(&n, 240); // Trigger the vulnerability
    return 0;
}
