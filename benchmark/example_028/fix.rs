use std::ffi::CString;
use std::os::raw::c_char;

fn safe_function(input: &str) {
    let buffer_size = 64;
    let mut buffer = vec![0; buffer_size];
    
    // Copy input safely, ensuring we don't exceed buffer size
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer_size - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Null-terminate the string

    // Convert buffer back to a string for printing
    let c_str = unsafe { CString::from_vec_unchecked(buffer) };
    println!("Buffer content: {}", c_str.to_string_lossy());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    safe_function(&input);
}
