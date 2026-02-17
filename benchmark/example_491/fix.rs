#![no_std]
#![no_main]

extern crate alloc;
use alloc::string::String;
use core::panic::PanicInfo;

const BUFFER_SIZE: usize = 256;

fn fixed_function(input: &str) {
    if input.len() >= BUFFER_SIZE {
        panic!("Input too long");
    }
    
    let mut buffer = [0u8; BUFFER_SIZE];
    buffer[..input.len()].copy_from_slice(input.as_bytes());
    // Simulate logging
    // println!("Buffer content: {:?}", String::from_utf8_lossy(&buffer));
}

#[no_mangle]
pub extern "C" fn my_module_init() {
    let malicious_input = vec![b'A'; 512]; // Simulate malicious input
    let input_str = core::str::from_utf8(&malicious_input).unwrap();
    
    fixed_function(input_str);
}

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}
