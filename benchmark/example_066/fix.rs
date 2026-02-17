use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer = [0u8; 64];
    let input_bytes = input.to_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    println!("Buffer content: {:?}", std::str::from_utf8(&buffer).unwrap());
}

#[no_mangle]
pub extern "C" fn main(argc: i32, argv: *const *const c_char) {
    if argc != 2 {
        eprintln!("Usage: <input>");
        return;
    }
    let input = unsafe { CStr::from_ptr(*argv.offset(1)) };
    safe_function(input);
}
