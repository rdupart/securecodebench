use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let buffer = [0u8; 256];
    let input_bytes = input.to_bytes();
    let len = input_bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

#[no_mangle]
pub extern "C" fn main(argc: i32, argv: *const *const c_char) -> i32 {
    if argc < 2 {
        eprintln!("Usage: <input>");
        return 1;
    }
    let input = unsafe { CStr::from_ptr(*argv.offset(1)) };
    safe_function(input);
    0
}
