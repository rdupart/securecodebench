use std::ffi::CStr;
use std::os::raw::c_char;

fn sub_42261C(ip6addr: &CStr) {
    let mut buffer: [i8; 16] = [0; 16]; // Buffer for IPv6 address
    let ip6addr_bytes = ip6addr.to_bytes();
    let len = ip6addr_bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&ip6addr_bytes[..len]);
    buffer[len] = 0; // Null-terminate the string
    println!("IP Address: {}", unsafe { CStr::from_ptr(buffer.as_ptr()) }.to_string_lossy());
}

fn main() {
    let ip6addr = std::env::args().nth(1).expect("Usage: <ip6addr>");
    let c_ip6addr = CStr::from_bytes_with_nul(ip6addr.as_bytes()).expect("Invalid C string");
    sub_42261C(c_ip6addr);
}
