use std::ffi::CString;
use std::os::raw::c_char;

fn execute_command(cmdinput: &str) {
    let buffer_size = 256;
    let mut buffer = vec![0; buffer_size];

    // Safely copy input to buffer
    let c_str = CString::new(cmdinput).expect("CString::new failed");
    let bytes = c_str.as_bytes_with_nul();
    let length = bytes.len().min(buffer_size - 1);
    buffer[..length].copy_from_slice(&bytes[..length]);
    
    // Print the command
    println!("Executing command: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <command>", args[0]);
        std::process::exit(1);
    }
    execute_command(&args[1]);
}
