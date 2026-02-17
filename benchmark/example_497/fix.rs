use std::ffi::CStr;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 64;

#[no_mangle]
pub extern "C" fn fixed_function(user_input: *const c_char) -> i32 {
    let input_length = unsafe { CStr::from_ptr(user_input).to_bytes().len() };

    // Check input length to prevent overflow
    if input_length >= BUFFER_SIZE {
        return -1; // Invalid input length
    }

    let mut buffer = [0u8; BUFFER_SIZE];
    unsafe {
        std::ptr::copy_nonoverlapping(user_input as *const u8, buffer.as_mut_ptr(), input_length);
    }

    // Process the buffer...
    println!("Buffer content: {:?}", buffer);
    0
}
