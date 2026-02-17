use std::ffi::CStr;
use std::os::raw::c_char;

fn process_nfc_data(data: &CStr) {
    let mut buffer = [0; 64];
    let data_bytes = data.to_bytes();
    
    // Prevent buffer overflow by copying only up to the buffer size
    let len = std::cmp::min(data_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&data_bytes[..len]);
    buffer[len] = 0; // Ensure null termination

    println!("Processed NFC data: {}", CStr::from_ptr(buffer.as_ptr()));
}

fn main() {
    let nfc_data = std::env::args().nth(1).expect("Usage: <nfc_data>");
    let c_str = CStr::from_bytes_with_nul(nfc_data.as_bytes()).expect("Invalid C string");
    process_nfc_data(c_str);
}
