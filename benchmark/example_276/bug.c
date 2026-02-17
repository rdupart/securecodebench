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
    // Vulnerable to integer overflow
    if (index < 0) {
        // Bypasses the check for maximum partitions
        partitions[index].partition_id = index; // This will cause memory corruption
        strncpy(partitions[index].name, name, sizeof(partitions[index].name));
        partition_count++;
    }
}

int main() {
    handlePartitionAdded(-1, "NewPartition");
    printf("Partition count: %d\n", partition_count);
    return 0;
}
