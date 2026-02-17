#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct tty_struct {
    void *disc_data;
};

struct hdlc_struct {
    struct tty_struct *tty;
    int flags;
};

void *trigger_vulnerability(void *arg) {
    struct hdlc_struct *hdlc = (struct hdlc_struct *)arg;
    hdlc_release(hdlc); // Trigger the race condition
    return NULL;
}

int main() {
    struct tty_struct tty;
    struct hdlc_struct *hdlc = malloc(sizeof(struct hdlc_struct));
    tty.disc_data = hdlc;

    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, trigger_vulnerability, hdlc);
    pthread_create(&thread2, NULL, trigger_vulnerability, hdlc);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    free(hdlc);
    return 0;
}
