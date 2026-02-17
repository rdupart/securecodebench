#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

struct keyring {
    int dead;
};

struct keyring *kr;

void *delete_keyring(void *arg) {
    sleep(1); // Ensure find_keyring_by_name is called first
    kr->dead = 1; // Simulate deletion
    return NULL;
}

void *access_keyring(void *arg) {
    if (kr->dead) {
        printf("Accessing dead keyring!\n");
    } else {
        printf("Accessing keyring!\n");
    }
    return NULL;
}

int main() {
    kr = malloc(sizeof(struct keyring));
    kr->dead = 0;

    pthread_t t1, t2;
    pthread_create(&t1, NULL, delete_keyring, NULL);
    pthread_create(&t2, NULL, access_keyring, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    free(kr);
    return 0;
}
