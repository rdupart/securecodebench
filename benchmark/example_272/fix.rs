struct PM3File {
    data: Option<String>,
}

fn process_pm3_file(file: &mut PM3File) {
    // Simulating processing of a .pm3 file
    file.data = Some("Sample data".to_string());

    // Properly handle memory without double free
    let data = file.data.take(); // Take ownership to avoid double free

    if let Some(ref d) = data {
        println!("Processed PM3 file data: {}", d);
    }
}

fn main() {
    let mut file = PM3File { data: None };
    process_pm3_file(&mut file);
}
