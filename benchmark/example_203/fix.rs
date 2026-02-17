use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let mut buffer: [u8; 64] = [0; 64]; // Fixed-size buffer
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Null-terminate
    println!("Buffer content: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    let input = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    safe_function(input);
}
