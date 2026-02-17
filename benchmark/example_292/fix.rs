use std::alloc::{alloc, dealloc, Layout};

const MAX_SIZE: usize = 1024;

struct CryptoData {
    length: usize,
    data: *mut u8,
}

fn process_crypto_data(crypto: &mut CryptoData) -> Result<(), &'static str> {
    if crypto.length == 0 || crypto.length > MAX_SIZE {
        return Err("Invalid length");
    }

    let alloc_size = crypto.length.checked_mul(std::mem::size_of::<u8>())
        .ok_or("Integer overflow")?;
    
    if alloc_size > MAX_SIZE * std::mem::size_of::<u8>() {
        return Err("Allocation size too large");
    }

    unsafe {
        crypto.data = alloc(Layout::from_size_align(alloc_size, std::mem::align_of::<u8>()).unwrap());
        if crypto.data.is_null() {
            return Err("Memory allocation failed");
        }
    }

    // Process data...
    Ok(())
}
