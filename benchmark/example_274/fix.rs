use std::ptr;

#[derive(Debug)]
struct StartupData {
    directory: *mut u16,
    options: *mut u16,
    std_input: *mut u16,
}

fn msg_to_event_log(level: i32, msg: &str) {
    println!("{}", msg);
}

fn return_last_error(pipe: usize, msg: &str) {
    println!("Error: {}", msg);
}

fn get_startup_data(pipe: usize, sud: &mut StartupData) -> bool {
    let bytes: usize = 1024; // Simulated byte size
    let size = bytes / std::mem::size_of::<u16>();
    let data: *mut u16 = unsafe { libc::malloc(bytes as libc::size_t) as *mut u16 };

    if data.is_null() {
        msg_to_event_log(1, "malloc failed");
        return_last_error(pipe, "malloc");
        return false;
    }

    // Simulated read
    let read = bytes;
    if bytes != read {
        msg_to_event_log(1, "ReadPipeAsync failed");
        return_last_error(pipe, "ReadPipeAsync");
        unsafe { libc::free(data as *mut libc::c_void) };
        return false;
    }

    if unsafe { *data.offset(size as isize - 1) } != 0 {
        msg_to_event_log(1, "Startup data is not NULL terminated");
        unsafe { libc::free(data as *mut libc::c_void) };
        return false;
    }

    sud.directory = data;
    true
}
