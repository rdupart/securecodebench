use std::io;

fn process_data(size: u32) {
    // Fixed code: check for integer overflow
    if size > u32::MAX / std::mem::size_of::<i32>() as u32 {
        panic!("Size too large, potential overflow");
    }

    let buffer_size = (size * std::mem::size_of::<i32>() as u32) as usize;
    let mut buffer: Vec<i32> = vec![0; buffer_size / std::mem::size_of::<i32>()];

    // Simulate processing data
    for i in 0..size {
        buffer[i as usize] = i as i32;
    }
}

fn main() {
    let mut input_size = String::new();
    println!("Enter size: ");
    io::stdin().read_line(&mut input_size).unwrap();
    let input_size: u32 = input_size.trim().parse().unwrap();
    
    process_data(input_size);
}
