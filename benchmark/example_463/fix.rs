use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_mac_filter(input: &CStr) {
    let buffer_size = 64;
    let mut buffer = [0u8; 64]; // Fixed buffer size
    let input_bytes = input.to_bytes();

    // Prevent buffer overflow
    let len = std::cmp::min(input_bytes.len(), buffer_size - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Ensure null termination

    println!("Buffer content: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <mac_address>", args[0]);
        return;
    }
    let input = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    safe_mac_filter(input);
}
