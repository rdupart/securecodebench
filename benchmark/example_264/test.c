#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void *trigger_vulnerability(void *arg) {
    concurrent_operations();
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
