#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define FOLL_TRIED  0x800   /* a retry, previous pass started an IO */
#define FOLL_MLOCK  0x1000  /* lock present pages */
#define FOLL_REMOTE 0x2000  /* we are working on non-current tsk/mm */

void *vulnerable_function(void *arg) {
    int flags = FOLL_TRIED | FOLL_MLOCK | FOLL_REMOTE;
    printf("Vulnerable flags: %d\n", flags);
    // Simulate a race condition
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, vulnerable_function, NULL);
    pthread_create(&thread2, NULL, vulnerable_function, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    return 0;
}
