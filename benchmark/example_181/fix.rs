use std::ffi::CStr;
use std::os::raw::c_char;

fn authenticate(input: &CStr) {
    let mut buffer = [0u8; 256];
    let input_bytes = input.to_bytes();
    let len = input_bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Authenticated: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    authenticate(CStr::from_bytes_with_nul(input.as_bytes()).unwrap());
}
