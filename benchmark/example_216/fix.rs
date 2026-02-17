use std::ptr;

const BUFFER_SIZE: usize = 256;

struct SafeStruct {
    buffer: [u8; BUFFER_SIZE],
}

fn safe_function(user_input: &[u8]) {
    if user_input.len() > BUFFER_SIZE {
        // Prevent buffer overflow
        return;
    }

    let mut safe_data = SafeStruct {
        buffer: [0; BUFFER_SIZE],
    };

    // Safe copy with bounds checking
    safe_data.buffer[..user_input.len()].copy_from_slice(user_input);

    // Process data...
}
