use std::ffi::CStr;
use std::os::raw::c_char;

fn fixed_function(input: &CStr) {
    let buffer: &mut [u8; 64] = &mut [0; 64];
    let input_bytes = input.to_bytes();
    
    // Proper bounds checking to prevent buffer overflow
    let len = input_bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination

    println!("Buffer content: {}", CStr::from_bytes_with_nul(buffer).unwrap().to_string_lossy());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).expect("Invalid input");
    fixed_function(c_input);
}
