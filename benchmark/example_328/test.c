#include <stdio.h>
#include <stdlib.h>

struct page {
    int is_dirty;
};

void trigger_vulnerability(struct page *new_page, struct page *old_page) {
    if (old_page == NULL) {
        // Simulate a NULL pointer dereference
        printf("Dereferencing NULL page!\n");
        return;
    }
    // Proceed with migration logic...
}

int main() {
    struct page *new_page = malloc(sizeof(struct page));
    struct page *old_page = NULL; // This will trigger the vulnerability
    trigger_vulnerability(new_page, old_page);
    free(new_page);
    return 0;
}
