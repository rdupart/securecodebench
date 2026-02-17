use std::ptr;
use std::ffi::c_void;

const IO_BUFFER_SIZE: usize = 256;

struct Iowarrior {
    buffer: *mut c_void,
}

impl Iowarrior {
    fn write(&mut self, data: &[u8]) -> Result<usize, &'static str> {
        if data.len() > IO_BUFFER_SIZE {
            return Err("Invalid size");
        }

        // Proper memory allocation
        self.buffer = unsafe { libc::malloc(IO_BUFFER_SIZE) };
        if self.buffer.is_null() {
            return Err("Memory allocation failed");
        }

        // Copy data safely
        unsafe {
            ptr::copy_nonoverlapping(data.as_ptr(), self.buffer as *mut u8, data.len());
        }

        Ok(data.len())
    }
}
