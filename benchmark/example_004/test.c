#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // This test case simulates an attack by providing a long path
    // that would overflow the buffer in the vulnerable code.
    char *malicious_path = "A long path that exceeds the buffer size....................................................";
    upload_shared_library(malicious_path);
    return 0;
}
