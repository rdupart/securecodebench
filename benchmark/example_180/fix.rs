use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: *const c_char) {
    let input_str = unsafe { CStr::from_ptr(input).to_string_lossy() };
    let buffer: &str = &input_str[..input_str.len().min(255)]; // Limit to 255 chars
    println!("Buffer content: {}", buffer);
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    safe_function(input.as_ptr() as *const c_char);
}
