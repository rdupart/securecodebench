use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer_size = 64;
    let mut buffer = [0u8; 64]; // Create a buffer of fixed size
    let input_bytes = input.to_bytes();
    
    // Copy input safely
    let len = input_bytes.len().min(buffer_size - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination

    // Print the buffer as a string
    println!("Buffer content: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).expect("Invalid C string");
    safe_function(c_input);
}
