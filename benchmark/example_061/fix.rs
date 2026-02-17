use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let buffer = c_str.to_string_lossy().into_owned();
    
    // Limit buffer size to prevent overflow
    let safe_buffer = &buffer[..buffer.len().min(64)];
    println!("Buffer content: {}", safe_buffer);
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input_string>");
    safe_function(input.as_ptr() as *const c_char);
}
