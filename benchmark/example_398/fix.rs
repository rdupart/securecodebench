use std::ffi::CString;
use std::ptr;

const MAX_LENGTH: usize = 1024;

fn process_diameter_request(request: &str) {
    let length = request.len();
    if length > MAX_LENGTH {
        println!("Request too long!");
        return;
    }

    // Safe calculation to avoid integer overflow
    let total_size = length + 10;
    if total_size < length || total_size > MAX_LENGTH + 10 {
        println!("Integer overflow detected!");
        return;
    }

    // Allocate buffer
    let buffer = vec![0u8; length];
    let c_string = CString::new(request).unwrap();
    unsafe {
        ptr::copy_nonoverlapping(c_string.as_ptr(), buffer.as_ptr(), length);
    }

    println!("Processed request: {}", request);
}

fn main() {
    let request = "A".repeat(MAX_LENGTH + 20); // Buffer for a potentially malicious request
    process_diameter_request(&request);
}
