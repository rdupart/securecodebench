use std::sync::{Arc, Mutex};
use std::thread;

struct PerfStruct {
    data: i32,
}

fn thread_func(shared_struct: Arc<Mutex<Option<PerfStruct>>>) {
    let mut lock = shared_struct.lock().unwrap();
    if let Some(_) = *lock {
        *lock = None; // Safely free the structure
    }
}

fn main() {
    let shared_struct = Arc::new(Mutex::new(Some(PerfStruct { data: 42 })));

    let shared_clone1 = Arc::clone(&shared_struct);
    let shared_clone2 = Arc::clone(&shared_struct);

    let thread1 = thread::spawn(move || thread_func(shared_clone1));
    let thread2 = thread::spawn(move || thread_func(shared_clone2));

    thread1.join().unwrap();
    thread2.join().unwrap();
}
