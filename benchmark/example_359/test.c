#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLAGS 10

typedef struct {
    char flags[MAX_FLAGS][20];
    int flag_count;
} ArchiveEntry;

void ae_strtofflags(ArchiveEntry *entry, const char *input);

int main() {
    ArchiveEntry entry = {0};
    // This input is designed to exceed the maximum number of flags
    ae_strtofflags(&entry, "flag1 flag2 flag3 flag4 flag5 flag6 flag7 flag8 flag9 flag10 flag11");
    return 0;
}
