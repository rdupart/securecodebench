use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [c_char; 64] = [0; 64]; // Fixed-size buffer
    let input_bytes = input.to_bytes();
    let len = input_bytes.len().min(buffer.len() - 1);
    let mut buffer = buffer;
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Buffer content: {:?}", CStr::from_ptr(buffer.as_ptr()));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: <program> <input>");
        return;
    }
    let input = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    safe_function(input);
}
