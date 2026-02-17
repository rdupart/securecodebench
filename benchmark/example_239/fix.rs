use std::ffi::CString;
use std::os::raw::c_char;

fn safe_function(input: &str) {
    let mut buffer: [c_char; 64] = [0; 64];
    let c_input = CString::new(input).unwrap();
    let len = c_input.as_bytes().len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&c_input.as_bytes()[..len]);
    buffer[len] = 0; // Null-terminate
    unsafe {
        println!("Buffer content: {}", CString::from_raw(buffer.as_mut_ptr()).to_string_lossy());
    }
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    safe_function(&input);
}
