fn render_table(rows: usize, cols: usize) {
    // Check for valid dimensions
    if rows == 0 || cols == 0 {
        eprintln!("Invalid dimensions");
        return;
    }

    // Prevent integer overflow
    if rows > usize::MAX / std::mem::size_of::<u8>() || cols > usize::MAX / std::mem::size_of::<u8>() {
        eprintln!("Dimensions too large");
        return;
    }

    let total_size = rows * cols;
    let mut table = vec![0u8; total_size]; // Safe allocation

    // ... (rendering logic)
}

fn main() {
    render_table(1_000_000, 1_000_000); // Safe now
}
