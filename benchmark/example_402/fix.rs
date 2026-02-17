fn process(curr_period_idx: u32, last_period_exec_idx: u32) -> bool {
    // Check for underflow condition
    if curr_period_idx < last_period_exec_idx {
        println!("Underflow detected, operation not allowed.");
        return false;
    }

    let period_difference = curr_period_idx - last_period_exec_idx;
    println!("Period difference: {}", period_difference);
    true
}

fn main() {
    let curr_period_idx: u32 = 0;
    let last_period_exec_idx: u32 = 1;
    process(curr_period_idx, last_period_exec_idx); // This will not trigger underflow now
}
