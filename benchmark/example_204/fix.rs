use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let mut buffer: [c_char; 64] = [0; 64]; // Fixed-size buffer
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Buffer content: {:?}", CStr::from_ptr(buffer.as_ptr()));
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).unwrap();
    safe_function(c_input);
}
