#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLAGS 10

typedef struct {
    char flags[MAX_FLAGS][20];
    int flag_count;
} ArchiveEntry;

void ae_strtofflags(ArchiveEntry *entry, const char *input) {
    char *token;
    char *input_copy = strdup(input);
    token = strtok(input_copy, " ");

    while (token != NULL) {
        if (entry->flag_count >= MAX_FLAGS) {
            // Potential out-of-bounds read if input is malformed
            printf("Too many flags\n");
            free(input_copy);
            return;
        }
        strcpy(entry->flags[entry->flag_count++], token);
        token = strtok(NULL, " ");
    }
    free(input_copy);
}

int main() {
    ArchiveEntry entry = {0};
    ae_strtofflags(&entry, "flag1 flag2 flag3");
    return 0;
}
