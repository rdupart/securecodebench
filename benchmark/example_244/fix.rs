use std::ffi::CString;
use std::os::raw::c_char;

fn process_key_mapping(input: &str) {
    let c_input = CString::new(input).expect("CString::new failed");
    let buffer = [0u8; 64]; // Fixed-size buffer
    let len = c_input.as_bytes_with_nul().len().min(buffer.len() - 1);
    let mut safe_buffer = [0u8; 64];
    safe_buffer[..len].copy_from_slice(&c_input.as_bytes_with_nul()[..len]);
    println!("Processed key mapping: {:?}", String::from_utf8_lossy(&safe_buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <key_mapping>", args[0]);
        std::process::exit(1);
    }
    process_key_mapping(&args[1]);
}
