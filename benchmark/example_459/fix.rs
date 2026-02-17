use std::ffi::CStr;
use std::os::raw::c_char;

fn handle_pptp_server(ip1: &CStr) {
    let mut buffer: [i8; 64] = [0; 64]; // Fixed-size buffer
    let ip1_bytes = ip1.to_bytes();
    let len = std::cmp::min(ip1_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&ip1_bytes[..len]);
    buffer[len] = 0; // Null-terminate the string
    println!("Configured PPTP Server IP: {:?}", CStr::from_ptr(buffer.as_ptr()));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <ip1>", args[0]);
        return;
    }
    let ip1 = CStr::from_bytes_with_nul(args[1].as_bytes()).expect("Invalid C string");
    handle_pptp_server(ip1);
}
