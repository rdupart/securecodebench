use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 256] = [0; 256];
    let input_bytes = input.to_bytes();
    let len = input_bytes.len().min(buffer.len() - 1);
    
    // Copy input safely
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    // Ensure null termination
    buffer[len] = 0;

    println!("Buffer content: {:?}", CStr::from_bytes_with_nul(&buffer).unwrap());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: <input>");
        return;
    }
    let input = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    safe_function(input);
}
