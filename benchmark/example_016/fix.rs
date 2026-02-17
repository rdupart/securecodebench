use std::ffi::CStr;
use std::os::raw::c_char;

fn process_form_data(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let str_slice = c_str.to_str().unwrap_or("");
    let buffer = &str_slice[..std::cmp::min(str_slice.len(), 255)];
    println!("Processed data: {}", buffer);
}

fn main() {
    let form_data = std::env::args().nth(1).expect("Usage: <form_data>");
    process_form_data(form_data.as_ptr() as *const c_char);
}
