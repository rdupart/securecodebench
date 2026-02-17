use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 256] = [0; 256];
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    // Ensure null termination
    buffer[len] = 0;
    println!("Buffer content: {:?}", std::str::from_utf8(&buffer).unwrap());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <input>", args[0]);
        return;
    }
    let input = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    safe_function(input);
}
