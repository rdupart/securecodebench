use std::fs::File;
use std::io::{self, Write};

struct Request {
    body: Option<Vec<u8>>, // Use Option to handle potential NULL
}

fn process_request(req: &Request) -> io::Result<()> {
    if let Some(body) = &req.body {
        let mut temp_file = File::create("/tmp/request_body.tmp")?;
        temp_file.write_all(body)?;
    } else {
        eprintln!("Request body is None or empty");
    }
    Ok(())
}

fn main() {
    let req = Request { body: None }; // Body is None, handled safely
    if let Err(e) = process_request(&req) {
        eprintln!("Error processing request: {}", e);
    }
}
