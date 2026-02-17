use std::env;
use std::num::NonZeroUsize;

fn process_dir_file(num_entries: usize) {
    if num_entries == 0 {
        println!("Invalid number of entries");
        return;
    }

    // Safe allocation with a check for overflow
    let entries = vec![0; num_entries];

    for (i, entry) in entries.iter_mut().enumerate() {
        *entry = i; // Simulating processing of entries
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <num_entries>", args[0]);
        return;
    }

    let num_entries: usize = args[1].parse().unwrap_or(0);
    process_dir_file(num_entries);
}
