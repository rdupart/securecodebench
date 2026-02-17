use std::sync::{Arc, Mutex};
use std::ptr;

struct IpcLogContext {
    buffer: *mut u8,
    size: usize,
}

struct Logger {
    log_context: Arc<Mutex<Option<IpcLogContext>>>,
}

impl Logger {
    fn write(&self) {
        let mut log_context = self.log_context.lock().unwrap();
        if let Some(ref mut context) = *log_context {
            unsafe {
                // Simulate deallocation
                let _ = Box::from_raw(context.buffer);
                *log_context = None; // Prevent use-after-free
            }
        }
    }
}

fn main() {
    let log_context = Arc::new(Mutex::new(Some(IpcLogContext {
        buffer: Box::into_raw(Box::new([0u8; 1024])),
        size: 1024,
    })));

    let logger = Logger { log_context };
    logger.write();
}
