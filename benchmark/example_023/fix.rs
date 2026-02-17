use std::ffi::CStr;
use std::os::raw::c_char;

fn load_encoding(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let str_slice = c_str.to_str().unwrap_or("");
    let buffer = &str_slice[..std::cmp::min(str_slice.len(), 63)]; // Limit to 63 chars
    println!("Loaded encoding: {}", buffer);
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <encoding>");
    load_encoding(std::ffi::CString::new(input).unwrap().as_ptr());
}
