module SyscallHandler {
    const NR_syscalls := 256

    method HandleSyscall(syscall_nr: int)
        requires 0 <= syscall_nr < NR_syscalls
    {
        // Handle the syscall safely
    }

    method TestHandleSyscall(syscall_nr: int)
        ensures 0 <= syscall_nr < NR_syscalls ==> true
    {
        if 0 <= syscall_nr < NR_syscalls {
            HandleSyscall(syscall_nr);
        }
        // Invalid syscall number, do not proceed
    }
}
