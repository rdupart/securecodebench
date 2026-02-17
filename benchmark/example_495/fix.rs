use std::ffi::CString;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 256;

fn fixed_function(input: &str) {
    let mut buffer = [0u8; BUFFER_SIZE];
    let input_bytes = input.as_bytes();
    let len = std::cmp::min(input_bytes.len(), BUFFER_SIZE - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination

    // Convert to CString for safe printing (simulated)
    let c_string = unsafe { CString::from_vec_unchecked(buffer.to_vec()) };
    println!("Buffer content: {:?}", c_string);
}
