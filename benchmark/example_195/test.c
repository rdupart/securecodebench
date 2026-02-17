#include <stdio.h>
#include <stdlib.h>

void compat_alloc_user_space(size_t len);

int main() {
    // Triggering the vulnerability with an oversized allocation
    compat_alloc_user_space(8192); // This should exceed the limit and cause unsafe behavior
    return 0;
}
