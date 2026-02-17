#include <stdio.h>
#include <stdlib.h>

struct sock {
    uint64_t sk_cookie;
    int sk_mark;
    struct sock *mc_list;
};

struct request_sock {
    struct sock *sk;
    int ir_mark;
    uint64_t ir_cookie;
};

void sock_reset_flag(struct sock *sk, int flag) {
    // Simulated flag reset
}

struct sock *inet_rsk(struct request_sock *req) {
    return req->sk;
}

void inet_csk_clone_lock(struct request_sock *req, struct sock *newsk) {
    sock_reset_flag(newsk, 1);
    newsk->mc_list = NULL; // Fix applied
    newsk->sk_mark = inet_rsk(req)->ir_mark;
    newsk->sk_cookie = inet_rsk(req)->ir_cookie;
}

int main() {
    struct sock *newsk = malloc(sizeof(struct sock));
    struct request_sock *req = malloc(sizeof(struct request_sock));
    req->sk = malloc(sizeof(struct sock));
    req->ir_mark = 5;
    req->ir_cookie = 10;

    inet_csk_clone_lock(req, newsk);

    // Trigger vulnerability scenario (not applicable here since fixed)
    free(req->sk);
    free(req);
    free(newsk);
    return 0;
}
