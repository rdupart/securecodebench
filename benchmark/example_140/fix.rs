use std::io;

fn process_data(size: u32) {
    if size > (u32::MAX / std::mem::size_of::<i32>() as u32) {
        eprintln!("Input size too large");
        return;
    }

    let buffer_size = (size as usize) * std::mem::size_of::<i32>();
    let mut buffer: Vec<i32> = Vec::with_capacity(size as usize);

    for i in 0..size {
        buffer.push(i as i32);
    }

    println!("Processed {} elements", size);
}

fn main() {
    let mut input_size = String::new();
    println!("Enter the number of elements: ");
    io::stdin().read_line(&mut input_size).unwrap();
    let input_size: u32 = input_size.trim().parse().unwrap();

    process_data(input_size);
}
