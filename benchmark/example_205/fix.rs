use std::ffi::CStr;
use std::os::raw::c_char;

fn process_image(input: &CStr) {
    let buffer_size = 256;
    let mut buffer = [0; 256]; // Fixed size buffer

    // Safely copy input to buffer
    let input_bytes = input.to_bytes();
    let len = input_bytes.len().min(buffer_size - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Null terminate

    println!("Processed image: {}", CStr::from_ptr(buffer.as_ptr()).to_string_lossy());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <image_data>", args[0]);
        return;
    }
    let input = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    process_image(input);
}
