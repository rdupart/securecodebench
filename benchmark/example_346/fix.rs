use std::ffi::CStr;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 256;

fn process_rpc_request(request: *const c_char) {
    let request_str = unsafe { CStr::from_ptr(request).to_string_lossy() };
    let mut buffer = [0u8; BUFFER_SIZE];
    
    // Safely copy the request into the buffer
    let bytes_to_copy = request_str.as_bytes().len().min(BUFFER_SIZE - 1);
    buffer[..bytes_to_copy].copy_from_slice(&request_str.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = 0; // Null-terminate the buffer

    println!("Processed request: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let rpc_request = std::env::args().nth(1).expect("Usage: <rpc_request>");
    process_rpc_request(rpc_request.as_ptr() as *const c_char);
}
