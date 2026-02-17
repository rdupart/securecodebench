struct PackLinuxElf64 {
    data: Option<Vec<u8>>,
}

impl PackLinuxElf64 {
    fn unpack(&mut self) {
        if self.data.is_none() {
            return;
        }

        let size = self.data.as_ref().unwrap().len();
        let temp = vec![0u8; size]; // Allocate new data

        self.data = Some(temp); // Assign new data
    }
}

fn main() {
    let mut pack = PackLinuxElf64 {
        data: Some(vec![0; 100]),
    };

    pack.unpack();
}
