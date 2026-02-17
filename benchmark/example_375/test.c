#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int job_id;
} print_job_t;

typedef struct {
    print_job_t *jobs;
    int job_count;
} print_queue_t;

void cupsdDoSelect(print_queue_t *queue) {
    for (int i = 0; i < queue->job_count; i++) {
        if (i == 5) {
            free(queue->jobs); // Vulnerability trigger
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
    // Accessing queue.jobs after it has been freed can cause a crash
    printf("Job count after select: %d\n", queue.job_count);
    return 0;
}
