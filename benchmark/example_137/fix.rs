fn copy_raw_data_to(dest: &mut Vec<i32>, src: &[i32]) {
    let dest_size = dest.len();
    let src_size = src.len();

    if src_size > dest_size {
        // Check for potential overflow
        if src_size > usize::MAX - dest_size {
            eprintln!("Integer overflow detected!");
            return; // Handle the error appropriately
        }
        let total_size = dest_size + src_size; // Safe now
        dest.extend_from_slice(&src[0..total_size]);
    }
}

fn main() {
    let dest_size = 10;
    let src_size = 20; // Malicious input
    let mut dest = vec![0; dest_size];
    let src: Vec<i32> = (0..src_size).collect();

    copy_raw_data_to(&mut dest, &src);
}
