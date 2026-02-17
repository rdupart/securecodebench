use std::ptr;

struct MyObject {
    data: i32,
}

struct Driver {
    obj: Option<Box<MyObject>>,
}

impl Driver {
    fn new() -> Self {
        let obj = Box::new(MyObject { data: 42 });
        Driver { obj: Some(obj) }
    }

    fn ioctl(&self, cmd: u32) -> Result<i32, &'static str> {
        match cmd {
            0x8000E038 => {
                if let Some(ref obj) = self.obj {
                    Ok(obj.data) // Safe access
                } else {
                    Err("Invalid object") // Return error if obj is not valid
                }
            }
            _ => Err("Invalid command"),
        }
    }
}

fn main() {
    let driver = Driver::new();
    match driver.ioctl(0x8000E038) {
        Ok(data) => println!("Data: {}", data),
        Err(e) => println!("Error: {}", e),
    }
}
