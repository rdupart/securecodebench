fn compat_alloc_user_space(len: usize) {
    const COMPAT_USER_SPACE_SIZE: usize = 4096;

    // Ensure that the requested length does not exceed the allowed size
    if len > COMPAT_USER_SPACE_SIZE {
        eprintln!("Requested length exceeds user space limit");
        return;
    }

    let user_space = vec![0u8; len]; // Safe allocation

    // Safe usage of the allocated memory
    // The vector will automatically be dropped and memory freed when it goes out of scope
}
