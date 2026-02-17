#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PARTITIONS 100

typedef struct {
    int partition_id;
    char name[32];
} Partition;

Partition partitions[MAX_PARTITIONS];
int partition_count = 0;

void handlePartitionAdded(int index, const char* name) {
    // Fixed: Check for negative index and ensure it does not exceed MAX_PARTITIONS
    if (index >= 0 && index < MAX_PARTITIONS) {
        partitions[index].partition_id = index;
        strncpy(partitions[index].name, name, sizeof(partitions[index].name));
        partition_count++;
    } else {
        printf("Invalid partition index: %d\n", index);
    }
}

int main() {
    handlePartitionAdded(-1, "NewPartition");
    printf("Partition count: %d\n", partition_count);
    return 0;
}
