use std::ffi::CStr;
use std::os::raw::c_char;

const MAX_CLUSTERIP_SIZE: usize = 256;

fn clusterip_proc_write(buffer: &[c_char], count: usize) -> Result<usize, &'static str> {
    if count >= MAX_CLUSTERIP_SIZE {
        return Err("Input too large");
    }

    let mut clusterip: [c_char; MAX_CLUSTERIP_SIZE] = [0; MAX_CLUSTERIP_SIZE];

    // Copy data safely
    clusterip[..count].copy_from_slice(&buffer[..count]);

    // Properly null-terminate the string
    clusterip[count] = 0; // Safe: count is verified

    // Process the clusterip data...

    Ok(count)
}
