use std::ffi::CStr;
use std::os::raw::c_char;

fn fixed_function(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let str_slice = c_str.to_str().unwrap_or("");
    let mut buffer = [0u8; 64];
    
    // Prevent buffer overflow by copying only up to the buffer size
    let bytes_to_copy = str_slice.as_bytes().len().min(buffer.len() - 1);
    buffer[..bytes_to_copy].copy_from_slice(&str_slice.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = 0; // Ensure null termination

    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    fixed_function(input.as_ptr() as *const c_char);
}
