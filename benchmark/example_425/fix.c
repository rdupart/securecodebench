#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t *PackPositions;
    size_t PackPositionsSize;
} CInArchive;

void ReadAndDecodePackedStreams(CInArchive *archive) {
    if (archive->PackPositionsSize == 0 || archive->PackPositions == NULL) {
        printf("Invalid PackPositions or size is zero.\n");
        return; // Early return to avoid null pointer dereference
    }
    
    size_t pos = archive->PackPositions[0];
    printf("Position: %zu\n", pos);
}

int main() {
    CInArchive *archive = (CInArchive *)malloc(sizeof(CInArchive));
    archive->PackPositionsSize = 0; // Simulate a malformed input
    archive->PackPositions = NULL; // This will not cause a crash now

    ReadAndDecodePackedStreams(archive);

    free(archive);
    return 0;
}
