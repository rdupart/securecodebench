use std::ffi::CStr;
use std::os::raw::c_char;

fn safe_function(input: &CStr) {
    let mut buffer: [u8; 10] = [0; 10];
    let input_bytes = input.to_bytes_with_nul();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    println!("Buffer content: {:?}", std::str::from_utf8(&buffer).unwrap());
}

#[no_mangle]
pub extern "C" fn main(argc: i32, argv: *const *const c_char) {
    if argc > 1 {
        let input = unsafe { CStr::from_ptr(*argv.add(1)) };
        safe_function(input);
    } else {
        println!("Usage: <input>");
    }
}
