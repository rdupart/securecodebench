use std::io::{self, Write, Read};

struct Connection {
    fd: i32,
}

fn roaming_read(connection: &mut Connection) -> io::Result<()> {
    let mut buffer = [0u8; 256];
    let len = unsafe { libc::read(connection.fd, buffer.as_mut_ptr() as *mut _, buffer.len() as libc::size_t) };
    
    if len > 0 {
        let data = String::from_utf8_lossy(&buffer[..len as usize]);
        println!("Data read: {}", data);
    }
    Ok(())
}

fn roaming_write(connection: &mut Connection, msg: &str) -> io::Result<()> {
    if msg.len() < 256 {
        unsafe {
            libc::write(connection.fd, msg.as_ptr() as *const _, msg.len() + 1);
        }
    }
    Ok(())
}

fn main() {
    let mut connection = Connection { fd: 1 }; // STDOUT for demonstration
    let _ = roaming_write(&mut connection, "Hello, World!");
    let _ = roaming_read(&mut connection);
}
