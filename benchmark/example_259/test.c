#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void *trigger_vulnerability(void *arg) {
    // Simulate concurrent writes to the debugfs
    for (int i = 0; i < 100; i++) {
        // Assume this function writes to the debugfs file
        debugfs_write(NULL, NULL, 1, NULL);
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, trigger_vulnerability, NULL);
    pthread_create(&thread2, NULL, trigger_vulnerability, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}
