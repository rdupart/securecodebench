struct Hunk {
    data: Option<Box<[u8; 100]>>,
}

fn another_hunk(hunk: &mut Hunk) {
    if let Some(data) = hunk.data.take() {
        // Data is dropped here, preventing double free
    }
}

fn main() {
    let mut hunk = Hunk {
        data: Some(Box::new([0; 100])),
    };
    another_hunk(&mut hunk);
}
