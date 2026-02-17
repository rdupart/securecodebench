#![no_std]
#![feature(allocator_api)]

extern crate alloc;
use alloc::string::String;
use core::ptr;

const BUFFER_SIZE: usize = 256;

fn fixed_function(input: &str) {
    let mut buffer = [0u8; BUFFER_SIZE];
    
    // Safe copy with bounds checking
    let bytes_to_copy = input.as_bytes().len().min(BUFFER_SIZE - 1);
    buffer[..bytes_to_copy].copy_from_slice(&input.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = 0; // Null-terminate

    // Use the buffer for something (e.g., logging)
    // println!("Buffer content: {:?}", core::str::from_utf8(&buffer).unwrap());
}

#[no_mangle]
pub extern "C" fn my_module_init() {
    let malicious_input = String::from_utf8(vec![b'A'; 511]).unwrap();
    fixed_function(&malicious_input);
}

#[no_mangle]
pub extern "C" fn my_module_exit() {
    // Cleanup if needed
}
