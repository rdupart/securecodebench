#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int job_id;
    // Other job-related fields
} print_job_t;

typedef struct {
    print_job_t *jobs;
    int job_count;
} print_queue_t;

void cupsdDoSelect(print_queue_t *queue) {
    for (int i = 0; i < queue->job_count; i++) {
        // Simulate client disconnection
        if (i == 5) {
            free(queue->jobs); // Use-after-free vulnerability
            queue->jobs = NULL; // Dangling pointer
            return;
        }
        printf("Processing job %d\n", queue->jobs[i].job_id);
    }
}

int main() {
    print_queue_t queue;
    queue.job_count = 10;
    queue.jobs = malloc(queue.job_count * sizeof(print_job_t));
    for (int i = 0; i < queue.job_count; i++) {
        queue.jobs[i].job_id = i + 1;
    }
    cupsdDoSelect(&queue);
    free(queue.jobs); // Freeing the jobs again, which is unsafe if already freed
    return 0;
}
