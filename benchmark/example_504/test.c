#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // This test case triggers the vulnerability by passing a small size
    char *args[] = {"/path/to/ntfs-3g", "testfile.txt", "5"};
    return main(3, args);
}
