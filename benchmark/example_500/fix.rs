use std::sync::{Arc, Mutex};
use std::thread;

struct VideoBuffer {
    data: Vec<u8>,
}

fn free_buffer(buffer: Arc<Mutex<Option<VideoBuffer>>>) {
    let mut buf = buffer.lock().unwrap();
    if let Some(_) = buf.take() {
        // Buffer is freed here
    }
}

fn main() {
    let buffer = Arc::new(Mutex::new(Some(VideoBuffer { data: vec![0; 1024] })));

    let buffer_clone1 = Arc::clone(&buffer);
    let handle1 = thread::spawn(move || {
        for _ in 0..1_000_000 {}
        free_buffer(buffer_clone1);
    });

    let buffer_clone2 = Arc::clone(&buffer);
    let handle2 = thread::spawn(move || {
        for _ in 0..1_000_000 {}
        free_buffer(buffer_clone2);
    });

    handle1.join().unwrap();
    handle2.join().unwrap();
}
