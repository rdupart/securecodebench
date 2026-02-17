use std::ffi::CStr;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 64;

#[no_mangle]
pub extern "C" fn safe_email_filter(input: *const c_char) {
    let input_str = unsafe { CStr::from_ptr(input).to_string_lossy() };
    let mut buffer = String::new();

    // Properly handle input to prevent buffer overflow
    if input_str.len() > BUFFER_SIZE - 1 {
        buffer.push_str(&input_str[..BUFFER_SIZE - 1]);
    } else {
        buffer.push_str(&input_str);
    }

    println!("Filtered email: {}", buffer);
}

fn main() {
    let email = std::env::args().nth(1).expect("Usage: <email>");
    safe_email_filter(email.as_ptr() as *const c_char);
}
