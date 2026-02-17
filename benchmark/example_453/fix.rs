use std::ffi::CStr;
use std::os::raw::c_char;

fn fixed_function(input: &CStr) {
    let mut buffer: [i8; 64] = [0; 64];
    let input_bytes = input.to_bytes();
    // Prevent buffer overflow by ensuring we only copy up to the buffer size
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Buffer content: {:?}", CStr::from_ptr(buffer.as_ptr()));
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).expect("Invalid input");
    fixed_function(c_input);
}
