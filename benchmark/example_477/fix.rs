use std::ffi::CString;
use std::os::raw::c_char;

fn process_document(input: &str) {
    let buffer_size = 256;
    let mut buffer = vec![0; buffer_size];
    
    let input_cstr = CString::new(input).expect("CString::new failed");
    let input_ptr = input_cstr.as_ptr();
    
    // Copy input to buffer safely
    let len = input.len().min(buffer_size - 1);
    buffer[..len].copy_from_slice(&input.as_bytes()[..len]);
    buffer[len] = 0; // Ensure null termination

    unsafe {
        println!("Processed document: {}", std::str::from_utf8_unchecked(&buffer));
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <document>", args[0]);
        std::process::exit(1);
    }
    process_document(&args[1]);
}
