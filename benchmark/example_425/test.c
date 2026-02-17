#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t *PackPositions;
    size_t PackPositionsSize;
} CInArchive;

void ReadAndDecodePackedStreams(CInArchive *archive);

int main() {
    CInArchive *archive = (CInArchive *)malloc(sizeof(CInArchive));
    archive->PackPositionsSize = 0; // Simulate a malformed input
    archive->PackPositions = NULL; // This will trigger the vulnerability

    ReadAndDecodePackedStreams(archive); // This should cause a crash in the vulnerable version

    free(archive);
    return 0;
}
