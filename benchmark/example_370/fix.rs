use std::alloc::{alloc, dealloc, Layout};
use std::ptr;

fn process_data(length: usize, data: &[u8]) {
    if length > 1000 {
        println!("Length exceeds maximum allowed size.");
        return;
    }

    // Prevent integer overflow by checking before allocation
    if length > std::usize::MAX / std::mem::size_of::<u8>() {
        println!("Length too large to allocate buffer safely.");
        return;
    }

    let layout = Layout::array::<u8>(length).unwrap();
    unsafe {
        let buffer = alloc(layout);
        if buffer.is_null() {
            eprintln!("Failed to allocate memory");
            return;
        }

        ptr::copy_nonoverlapping(data.as_ptr(), buffer, length);
        println!("Processed data: {:?}", std::slice::from_raw_parts(buffer, length));
        dealloc(buffer, layout);
    }
}

fn main() {
    let data = b"Sample data";
    let length = 2000; // Simulating a safe scenario
    process_data(length, data);
}
