use std::ffi::CString;
use std::os::raw::c_char;

fn safe_function(input: &str) {
    let buffer_size = 64;
    let mut buffer = vec![0; buffer_size];

    // Copy input safely
    let c_input = CString::new(input).unwrap();
    let len = c_input.as_bytes().len().min(buffer_size - 1);
    buffer[..len].copy_from_slice(&c_input.as_bytes()[..len]);
    buffer[len] = 0; // Ensure null termination

    // Print buffer content
    let output = CString::from_vec_with_nul(buffer).unwrap();
    println!("Buffer content: {}", output.to_string_lossy());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    safe_function(&input);
}
