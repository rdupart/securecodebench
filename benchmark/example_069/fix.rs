use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 256] = [0; 256];
    let input_bytes = input.to_bytes();
    let len = input_bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    println!("Buffer content: {:?}", std::str::from_utf8(&buffer).unwrap());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).unwrap();
    safe_function(c_input);
}
