use std::sync::{Arc, Mutex};

struct PowerStats {
    data: Vec<i32>,
}

fn read_power_stats() {
    let power_stats = Arc::new(Mutex::new(PowerStats { data: vec![0; 10] }));

    // Locking to prevent race condition
    let _lock = power_stats.lock().unwrap();
    // Simulate processing
    // No double free as Rust manages memory safely
}

fn main() {
    read_power_stats();
}
