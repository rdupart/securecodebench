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
    if (index < 0) {
        partitions[index].partition_id = index; // Vulnerable line
        strncpy(partitions[index].name, name, sizeof(partitions[index].name));
        partition_count++;
    }
}

int main() {
    // Triggering the vulnerability
    handlePartitionAdded(-1, "TestPartition");
    printf("Partition count: %d\n", partition_count);
    return 0;
}
