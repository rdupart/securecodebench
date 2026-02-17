use std::ffi::CStr;
use std::os::raw::c_char;
use std::ptr;

fn safe_function(input: *const c_char) {
    let c_str = unsafe {
        assert!(!input.is_null());
        CStr::from_ptr(input)
    };
    let length = c_str.to_bytes().len();
    
    if length > std::usize::MAX - 1 {
        panic!("Input too long");
    }
    
    let buffer = vec![0u8; length + 1];
    let mut buffer = buffer.into_boxed_slice();
    buffer[..length].copy_from_slice(c_str.to_bytes());
    
    println!("Buffer contains: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let user_input = std::ffi::CString::new("This is a test input.").unwrap();
    safe_function(user_input.as_ptr());
}
