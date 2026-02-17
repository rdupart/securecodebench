use std::ffi::CStr;
use std::os::raw::c_char;
use std::ptr;

extern "C" {
    fn malloc(size: usize) -> *mut c_char;
    fn free(ptr: *mut c_char);
}

fn read_string(input: &CStr) {
    let len = input.to_bytes().len();
    
    // Check for potential integer overflow
    if len.checked_add(1).is_none() {
        eprintln!("Input string is too long");
        return;
    }

    unsafe {
        let buffer = malloc(len + 1);
        if buffer.is_null() {
            eprintln!("Memory allocation failed");
            return;
        }

        // Safe copy since we checked for overflow
        ptr::copy_nonoverlapping(input.as_ptr(), buffer, len);
        *buffer.add(len) = 0; // Null-terminate the string

        println!("Read string: {:?}", CStr::from_ptr(buffer));
        free(buffer);
    }
}

fn main() {
    // Example usage
}
