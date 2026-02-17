use std::sync::{Arc, Mutex};
use std::thread;

struct SharedData {
    data: Option<Box<i32>>,
}

fn thread_func(shared: Arc<Mutex<SharedData>>) {
    let mut shared = shared.lock().unwrap();
    if let Some(data) = shared.data.take() { // Safely take the data
        drop(data); // Free the memory
    }
}

fn main() {
    let shared = Arc::new(Mutex::new(SharedData {
        data: Some(Box::new(42)),
    }));

    let mut handles = vec![];

    for _ in 0..2 {
        let shared_clone = Arc::clone(&shared);
        let handle = thread::spawn(move || {
            thread_func(shared_clone);
        });
        handles.push(handle);
    }

    for handle in handles {
        handle.join().unwrap();
    }
}
