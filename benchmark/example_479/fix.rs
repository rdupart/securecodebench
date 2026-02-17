struct Ne2000 {
    buffer: [u8; 256],
}

impl Ne2000 {
    fn new() -> Self {
        Ne2000 { buffer: [0; 256] }
    }

    fn ioport_write(&mut self, port: u16, value: u8) {
        if port < 0x300 || port >= 0x300 + 256 {
            println!("Out of bounds write attempt at port: {:x}", port);
            return;
        }
        self.buffer[(port - 0x300) as usize] = value; // Safe write
    }

    fn ioport_read(&self, port: u16) {
        if port < 0x300 || port >= 0x300 + 256 {
            println!("Out of bounds read attempt at port: {:x}", port);
            return;
        }
        println!("Read value: {:x}", self.buffer[(port - 0x300) as usize]); // Safe read
    }
}

fn main() {
    let mut ne2000 = Ne2000::new();
    ne2000.ioport_write(0x301, 0xFF); // Valid write
    ne2000.ioport_read(0x301);        // Valid read
}
