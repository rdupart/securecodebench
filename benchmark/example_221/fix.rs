use std::ffi::CStr;
use std::os::raw::c_char;

const BUFFER_SIZE: usize = 256;

#[repr(C)]
struct DeviceData {
    buffer: [c_char; BUFFER_SIZE],
}

fn device_ioctl(cmd: u32, arg: *const c_char) -> Result<(), &'static str> {
    if cmd == 1 { // IOCTL_SET_BUFFER
        let user_buffer = unsafe { CStr::from_ptr(arg).to_bytes() };
        let buffer_size = user_buffer.len();
        
        if buffer_size > BUFFER_SIZE {
            return Err("Input buffer too large");
        }
        
        let mut dev_data = DeviceData {
            buffer: [0; BUFFER_SIZE],
        };
        
        dev_data.buffer[..buffer_size].copy_from_slice(user_buffer);
        Ok(())
    } else {
        Err("Invalid command")
    }
}
