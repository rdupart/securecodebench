#include <stdio.h>
#include <stdbool.h>

#define NR_syscalls 1024

// Simulated function to get syscall number
int trace_get_syscall_nr(void *current, void *regs) {
    return 0; // Simulating a syscall number
}

// Simulated function to test if a syscall is enabled
bool test_bit(int syscall_nr, bool *enabled_syscalls) {
    return enabled_syscalls[syscall_nr];
}

bool enabled_perf_enter_syscalls[NR_syscalls] = { false };
bool enabled_perf_exit_syscalls[NR_syscalls] = { false };

void handle_syscall(void *current, void *regs) {
    int syscall_nr;

    syscall_nr = trace_get_syscall_nr(current, regs);
    if (syscall_nr < 0 || syscall_nr >= NR_syscalls)
        return;

    if (!test_bit(syscall_nr, enabled_perf_enter_syscalls))
        return;

    syscall_nr = trace_get_syscall_nr(current, regs);
    if (syscall_nr < 0 || syscall_nr >= NR_syscalls)
        return;

    if (!test_bit(syscall_nr, enabled_perf_exit_syscalls))
        return;
}
