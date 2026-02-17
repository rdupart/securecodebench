use std::ffi::CStr;
use std::os::raw::c_char;

fn get_parent_control_info(mac: *const c_char) {
    let mac_str = unsafe { CStr::from_ptr(mac).to_string_lossy() };
    let buffer = mac_str.as_ref();
    let safe_buffer = &buffer[..buffer.len().min(31)]; // Limit to 31 chars
    println!("MAC Address: {}", safe_buffer);
}

fn main() {
    let mac_address = std::env::args().nth(1).expect("Usage: <mac_address>");
    get_parent_control_info(mac_address.as_ptr() as *const c_char);
}
