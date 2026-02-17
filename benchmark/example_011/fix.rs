use std::ffi::CStr;
use std::os::raw::c_char;

#[no_mangle]
pub extern "C" fn safe_function(input: *const c_char) {
    let c_str = unsafe { CStr::from_ptr(input) };
    let input_str = c_str.to_string_lossy();
    
    // Allocate a buffer with a fixed size
    let mut buffer = [0u8; 256];
    // Copy input safely
    let bytes = input_str.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Null-terminate the string

    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}
