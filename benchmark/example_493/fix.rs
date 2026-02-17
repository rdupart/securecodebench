use std::ffi::CString;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 256;

fn fixed_function(input: &CString) {
    let mut buffer: [c_char; BUFFER_SIZE] = [0; BUFFER_SIZE];

    // Safe copy using Rust's built-in safety
    let input_cstr = input.as_c_str();
    let bytes = input_cstr.to_bytes_with_nul();
    let len = bytes.len().min(BUFFER_SIZE - 1);
    buffer[..len].copy_from_slice(&bytes[..len - 1]);
    buffer[len - 1] = 0; // Null-terminate

    println!("Buffer content: {:?}", CString::from_raw(buffer.as_mut_ptr()));
}

fn main() {
    let malicious_input = CString::new(vec![b'A'; 511]).unwrap();
    fixed_function(&malicious_input);
}
