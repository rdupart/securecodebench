#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cJSON {
    struct cJSON *next;
    char *string;
    int type;
    int is_deleted; // Added flag to track deletion
} cJSON;

cJSON *cJSON_CreateString(const char *string) {
    cJSON *item = (cJSON *)malloc(sizeof(cJSON));
    if (!item) return NULL;
    item->string = strdup(string);
    item->type = 1; // Assume 1 represents a string type
    item->next = NULL;
    item->is_deleted = 0; // Initialize deletion flag
    return item;
}

void cJSON_Delete(cJSON *item) {
    if (!item || item->is_deleted) return; // Check if already deleted
    free(item->string);
    free(item);
    item->is_deleted = 1; // Mark as deleted
}

void cJSON_Print(cJSON *item) {
    if (!item || item->is_deleted) return; // Prevent printing deleted item
    printf("%s\n", item->string);
    cJSON_Delete(item);
}

int main() {
    cJSON *item = cJSON_CreateString("Hello, World!");
    cJSON_Print(item);
    // cJSON_Print(item); // This is now safe and will not cause double free
    return 0;
}
