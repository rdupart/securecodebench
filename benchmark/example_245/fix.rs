use std::fs::File;
use std::io::{self, Read};
use std::process;

fn process_rtf(rtf_data: &str) {
    if rtf_data.len() > 256 {
        eprintln!("RTF data too large");
        return;
    }
    let buffer: &str = &rtf_data[..rtf_data.len()];
    println!("Processed RTF: {}", buffer);
}

fn main() {
    if std::env::args().len() < 2 {
        eprintln!("Usage: <program> <rtf_file>");
        process::exit(1);
    }

    let filename = std::env::args().nth(1).unwrap();
    let mut file = File::open(&filename).unwrap_or_else(|_| {
        eprintln!("Failed to open file");
        process::exit(1);
    });

    let mut rtf_data = String::new();
    file.read_to_string(&mut rtf_data).expect("Failed to read file");

    process_rtf(&rtf_data);
}
