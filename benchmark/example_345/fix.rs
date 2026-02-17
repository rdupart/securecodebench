use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 64] = [0; 64];
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    // Ensure null termination
    buffer[len] = 0;
    println!("Buffer content: {:?}", CStr::from_bytes_with_nul(&buffer).unwrap());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = std::ffi::CString::new(input).expect("CString::new failed");
    safe_function(&c_input);
}
