use std::ptr;

const BUFFER_SIZE: usize = 256;

struct AdspRpcMsg {
    buffer: [u8; BUFFER_SIZE],
}

fn fixed_function(msg: &AdspRpcMsg, size: usize) {
    let size = if size > BUFFER_SIZE { BUFFER_SIZE } else { size };

    let kernel_buffer: Vec<u8> = vec![0; size];

    // Safe copy from user space (simulated)
    unsafe {
        ptr::copy_nonoverlapping(msg.buffer.as_ptr(), kernel_buffer.as_mut_ptr(), size);
    }

    // Process the data...
}

fn main() {
    // Example usage
}
