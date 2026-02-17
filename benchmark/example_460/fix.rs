use std::ffi::CStr;
use std::os::raw::c_char;

fn handle_pptp_user_setting(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let input_str = c_str.to_string_lossy();
    
    let delno: i32 = input_str.parse().unwrap_or(-1);

    if delno < 0 || delno > 100 {
        println!("Invalid delno value");
        return;
    }

    let buffer: &str = &input_str;
    let buffer = &buffer[..buffer.len().min(63)]; // Prevent overflow

    println!("Buffer content: {}", buffer);
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    handle_pptp_user_setting(input.as_ptr() as *const c_char);
}
