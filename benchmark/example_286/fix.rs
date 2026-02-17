fn virtual_file_ex(num_files: usize) {
    // Check for potential overflow
    if num_files > usize::MAX / std::mem::size_of::<*const u8>() {
        eprintln!("Invalid number of files");
        return;
    }

    let mut file_names: Vec<String> = Vec::with_capacity(num_files);
    for i in 0..num_files {
        file_names.push(format!("file{}.txt", i));
    }

    // No need to free memory manually in Rust
}

fn main() {
    virtual_file_ex(100); // Safe usage
}
