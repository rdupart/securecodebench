use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer: [u8; 256] = [0; 256];
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    // Ensure null-termination
    buffer[len] = 0;
    println!("Buffer content: {:?}", std::str::from_utf8(&buffer).unwrap());
}

extern "C" fn main(argc: i32, argv: *const *const c_char) {
    if argc < 2 {
        println!("Usage: <input_string>");
        return;
    }
    let input = unsafe { CStr::from_ptr(*argv.offset(1)) };
    safe_function(input);
}
