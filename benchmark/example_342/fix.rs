use std::ffi::CStr;
use std::os::raw::c_char;

fn fixed_function(input: &CStr) {
    let buffer: [u8; 64] = [0; 64];
    let input_bytes = input.to_bytes_with_nul();
    let len = input_bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    println!("Buffer content: {:?}", CStr::from_bytes_with_nul(&buffer).unwrap());
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).unwrap();
    fixed_function(c_input);
}
