#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cJSON {
    struct cJSON *next;
    char *string;
    int type;
} cJSON;

cJSON *cJSON_CreateString(const char *string) {
    cJSON *item = (cJSON *)malloc(sizeof(cJSON));
    if (!item) return NULL;
    item->string = strdup(string);
    item->type = 1; // Assume 1 represents a string type
    item->next = NULL;
    return item;
}

void cJSON_Delete(cJSON *item) {
    if (!item) return;
    free(item->string);
    free(item);
}

void cJSON_Print(cJSON *item) {
    if (!item) return;
    printf("%s\n", item->string);
    cJSON_Delete(item); // Vulnerable: double free if cJSON_Print is called again
}

int main() {
    cJSON *item = cJSON_CreateString("Hello, World!");
    cJSON_Print(item);
    cJSON_Print(item); // This will cause a double free
    return 0;
}
