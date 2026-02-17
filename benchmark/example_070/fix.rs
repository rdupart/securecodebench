use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 256] = [0; 256];
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input_string>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).expect("Invalid input");
    safe_function(c_input);
}
