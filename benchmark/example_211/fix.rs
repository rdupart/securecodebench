use std::ffi::CStr;
use std::os::raw::c_char;

fn parse_powerpoint95(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let str_slice = c_str.to_str().unwrap_or("");
    let buffer = &str_slice[..std::cmp::min(str_slice.len(), 255)];
    println!("Parsed data: {}", buffer);
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <powerpoint_file>");
    parse_powerpoint95(input.as_ptr() as *const c_char);
}
