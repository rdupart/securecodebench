#![no_std]
#![feature(allocator_api)]

extern crate alloc;
use alloc::string::String;
use core::ptr;

const BUFFER_SIZE: usize = 256;

fn safe_function(input: &str) {
    let mut buffer = [0u8; BUFFER_SIZE];
    let bytes_to_copy = input.len().min(BUFFER_SIZE - 1);
    buffer[..bytes_to_copy].copy_from_slice(&input.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = 0; // Null-terminate
    // Print buffer content (assuming a suitable print function exists)
}

#[no_mangle]
pub extern "C" fn my_module_init() {
    let malicious_input = String::from("A".repeat(511));
    safe_function(&malicious_input);
}

#[no_mangle]
pub extern "C" fn my_module_exit() {
    // Cleanup code if necessary
}
