#include <stdio.h>
#include <stdlib.h>
#include <stdatomic.h>

struct request {
    void *cmd;
    void *__cmd;
};

struct sg_device {
    atomic_int detaching;
};

struct sg_request {
    struct request *rq;
    void *bio;
};

void trigger_vulnerability(struct sg_device *sdp, struct sg_request *srp) {
    atomic_store(&sdp->detaching, 1);
    srp->bio = malloc(1); // Simulating bio allocation
    srp->rq = malloc(sizeof(struct request));
    srp->rq->cmd = malloc(10); // Simulating command allocation
    srp->rq->__cmd = srp->rq->cmd; // Setting __cmd to the same pointer

    // This call may lead to double free if not handled properly
    sg_common_write(sdp, srp);
}

int main() {
    struct sg_device sdp = {0};
    struct sg_request srp = {0};

    trigger_vulnerability(&sdp, &srp);

    free(srp.rq->cmd);
    free(srp.rq);
    free(srp.bio);
    return 0;
}
