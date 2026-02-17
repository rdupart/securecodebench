use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let mut buffer: [i8; 64] = [0; 64];
    let input_len = input.to_bytes().len();
    let copy_len = if input_len < buffer.len() { input_len } else { buffer.len() - 1 };
    
    // Safe copy with null-termination
    buffer[..copy_len].copy_from_slice(&input.to_bytes()[..copy_len]);
    buffer[copy_len] = 0; // Null-terminate

    unsafe {
        println!("Buffer content: {}", CStr::from_ptr(buffer.as_ptr()));
    }
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    let c_input = CStr::from_bytes_with_nul(input.as_bytes()).expect("Invalid input");
    safe_function(c_input);
}
