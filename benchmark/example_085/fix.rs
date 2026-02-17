use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let buffer = c_str.to_bytes();
    let truncated = &buffer[..buffer.len().min(255)];
    let output = std::str::from_utf8(truncated).unwrap_or("");
    println!("Buffer content: {}", output);
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    safe_function(input.as_ptr() as *const c_char);
}
