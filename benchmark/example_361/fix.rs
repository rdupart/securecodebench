fn cp_strips(num_strips: usize, bytecounts: &[usize]) {
    for i in 0..num_strips {
        // Check bounds to prevent out-of-bounds access
        if i >= bytecounts.len() {
            println!("Index out of bounds: {}", i);
            return;
        }
        if bytecounts[i] == usize::MAX {
            println!("Invalid bytecount: {}", bytecounts[i]);
            return;
        }
        // Allocate memory safely
        let data = vec![0u8; bytecounts[i]];
        // Process data...
    }
}

fn main() {
    let bytecounts = vec![10, 20, 30]; // Example bytecounts
    cp_strips(3, &bytecounts); // Correct number of strips
}
