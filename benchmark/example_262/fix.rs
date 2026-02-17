use std::sync::{Arc, Mutex};
use std::thread;

struct TouchPanel {
    data: Vec<i32>,
}

fn free_touch_panel(tp: Arc<Mutex<Option<TouchPanel>>>) {
    let mut tp_opt = tp.lock().unwrap();
    if let Some(_) = tp_opt.take() {
        // Memory is freed when the Option is dropped
    }
}

fn main() {
    let tp = Arc::new(Mutex::new(Some(TouchPanel { data: vec![0; 10] })));

    let tp_clone1 = Arc::clone(&tp);
    let tp_clone2 = Arc::clone(&tp);

    let t1 = thread::spawn(move || free_touch_panel(tp_clone1));
    let t2 = thread::spawn(move || free_touch_panel(tp_clone2));

    t1.join().unwrap();
    t2.join().unwrap();
}
