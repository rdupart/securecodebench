#include <stdio.h>
#include <stdbool.h>

#define NR_syscalls 256 // Example syscall limit
bool enabled_perf_enter_syscalls[NR_syscalls] = {false};

int trace_get_syscall_nr(void *current, void *regs) {
    return -1; // Simulating an invalid syscall number for demonstration
}

void handle_syscall(void *current, void *regs) {
    int syscall_nr;

    syscall_nr = trace_get_syscall_nr(current, regs);
    if (syscall_nr < 0 || syscall_nr >= NR_syscalls)
        return;

    // This part should not be reached with an invalid syscall number
    printf("Handling syscall: %d\n", syscall_nr);
}

int main() {
    void *current = NULL;
    void *regs = NULL;
    handle_syscall(current, regs); // This should trigger the vulnerability
    return 0;
}
