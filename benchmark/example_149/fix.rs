use std::alloc::{alloc, dealloc, Layout};
use std::ptr;

fn opj_aligned_malloc(size: usize) -> *mut u8 {
    // Check for potential overflow before allocation
    if size == 0 || size > usize::MAX - std::mem::size_of::<*mut u8>() {
        return ptr::null_mut(); // Prevent overflow
    }

    let layout = Layout::from_size_align(size + std::mem::size_of::<*mut u8>(), 1).unwrap();
    unsafe {
        let ptr = alloc(layout);
        if ptr.is_null() {
            return ptr::null_mut();
        }
        return ptr;
    }
}

fn process_jpeg2000_data(data_size: usize) {
    let data = opj_aligned_malloc(data_size);
    if data.is_null() {
        eprintln!("Memory allocation failed");
        return;
    }
    // Process data...
    unsafe { dealloc(data, Layout::from_size_align(data_size + std::mem::size_of::<*mut u8>(), 1).unwrap()) };
}

fn main() {
    let large_size = usize::MAX; // This will not cause an overflow now
    process_jpeg2000_data(large_size);
}
