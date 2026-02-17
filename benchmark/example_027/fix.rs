struct GrantMap {
    refs: [u64; 1024],
}

impl GrantMap {
    fn map_grant_ref(&mut self, index: usize) {
        if index < self.refs.len() {
            self.refs[index] = 1; // Safe write within bounds
        } else {
            eprintln!("Index out of bounds: {}", index);
        }
    }
}

fn main() {
    let mut gmap = GrantMap { refs: [0; 1024] };
    gmap.map_grant_ref(1023); // Valid index
    gmap.map_grant_ref(1024); // Invalid index, will print error
}
