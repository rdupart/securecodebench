fn process_pdf(pdf_data: &str) {
    let buffer_size = 256;
    let mut buffer = String::with_capacity(buffer_size);
    // Safely copy data, limiting to buffer size
    buffer.push_str(&pdf_data[..buffer_size.min(pdf_data.len())]);
    println!("Processed PDF data: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <pdf_data>", args[0]);
        std::process::exit(1);
    }
    process_pdf(&args[1]);
}
