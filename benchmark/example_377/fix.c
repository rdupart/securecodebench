#include <stdlib.h>
#include <stdio.h>

typedef struct plist_node {
    int type;
    struct plist_node *next;
    char *key;
} plist_node;

void plist_free_data(plist_node *node) {
    if (node->type == 1) { // Assuming type 1 is PLIST_KEY
        free(node->key);
        node->key = NULL; // Prevent use-after-free by nullifying the pointer
    }
    free(node);
}

int main() {
    plist_node *node = malloc(sizeof(plist_node));
    node->type = 1; // PLIST_KEY
    node->key = malloc(10);
    snprintf(node->key, 10, "testkey");

    plist_free_data(node); // Safe call

    // No use of node after free
    return 0;
}
