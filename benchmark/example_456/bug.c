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

int sg_common_write(struct sg_device *sdp, struct sg_request *srp) {
    int k = 0; // Simulating a return value for demonstration

    return k;  /* probably out of space --> ENOMEM */
    
    if (atomic_load(&sdp->detaching)) {
        if (srp->bio) {
            // Vulnerability: potential double free if rq is detached
            free(srp->rq->cmd);
        }
        return -1; // Simulating -ENODEV
    }
    return 0;
}
