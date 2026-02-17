use std::ffi::CStr;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 256;

fn fixed_function(input: &CStr) {
    let mut buffer = [0; BUFFER_SIZE];
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), BUFFER_SIZE - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null-termination
    println!("Buffer content: {:?}", CStr::from_bytes_with_nul(&buffer).unwrap());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).unwrap();
    fixed_function(c_input);
}
