#[derive(Debug)]
struct Format {
    num_unpack_streams: usize,
}

fn read_substreams_info(f: &[Format]) -> Result<(), &'static str> {
    let mut unpack_streams: usize = 0;

    for stream in f {
        if stream.num_unpack_streams == 0 {
            return Err("Invalid number of unpack streams");
        }
        if stream.num_unpack_streams > UMAX_ENTRY {
            return Err("Number of unpack streams exceeds maximum entry");
        }
        if unpack_streams > usize::MAX - UMAX_ENTRY {
            return Err("Integer overflow detected");
        }
        unpack_streams += stream.num_unpack_streams;
    }
    Ok(())
}

const UMAX_ENTRY: usize = 1000;

fn main() {
    let formats = vec![Format { num_unpack_streams: 500 }, Format { num_unpack_streams: 600 }];
    match read_substreams_info(&formats) {
        Ok(_) => println!("Success"),
        Err(e) => println!("Error: {}", e),
    }
}
