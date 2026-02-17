use std::sync::{Arc, Mutex};
use std::thread;

struct GrantTable {
    data: Vec<i32>,
}

fn free_grant_table(grant_table: &mut Option<GrantTable>) {
    *grant_table = None;
}

fn thread_func(grant_table: Arc<Mutex<Option<GrantTable>>>) {
    let mut table = grant_table.lock().unwrap();
    free_grant_table(&mut *table);
    *table = Some(GrantTable { data: vec![0; 10] });
}

fn main() {
    let grant_table = Arc::new(Mutex::new(Some(GrantTable { data: vec![0; 10] })));

    let grant_table_clone1 = Arc::clone(&grant_table);
    let grant_table_clone2 = Arc::clone(&grant_table);

    let t1 = thread::spawn(move || thread_func(grant_table_clone1));
    let t2 = thread::spawn(move || thread_func(grant_table_clone2));

    t1.join().unwrap();
    t2.join().unwrap();
}
