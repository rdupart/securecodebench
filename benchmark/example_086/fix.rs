use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 64] = [0; 64];
    let input_bytes = input.to_bytes();
    let length = input_bytes.len().min(buffer.len() - 1);
    buffer[..length].copy_from_slice(&input_bytes[..length]);
    println!("Buffer content: {:?}", CStr::from_bytes_with_nul(&buffer).unwrap());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).expect("Invalid input");
    safe_function(c_input);
}
