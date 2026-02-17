struct JasStream {
    buf: Option<Vec<u8>>,
}

fn mem_close(stream: &mut JasStream, bufsize: usize) -> Result<(), ()> {
    assert!(bufsize >= 0);
    if let Some(ref mut buf) = stream.buf {
        if bufsize == 0 {
            return Ok(());
        }
        let new_buf = Vec::with_capacity(bufsize);
        *buf = new_buf;
    } else {
        return Err(());
    }
    Ok(())
}

fn main() {
    let mut stream = JasStream { buf: Some(vec![0; 10]) };
    let _ = mem_close(&mut stream, 20);
}
