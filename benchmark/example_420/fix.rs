struct ImageComponent {
    data: Option<Vec<u8>>,
    width: usize,
    height: usize,
}

struct Image {
    comps: Vec<ImageComponent>,
}

fn imagetobmp(image: &mut Image) {
    if image.comps.is_empty() {
        return; // Early return if no components
    }

    for comp in &mut image.comps {
        if comp.data.is_none() {
            // Initialize data to prevent NULL dereference
            comp.data = Some(vec![0; comp.width * comp.height]);
        }
        // Process comp.data safely
        println!("Processing component");
    }
}

fn main() {
    let mut img = Image {
        comps: vec![ImageComponent {
            data: None, // Simulate uninitialized data
            width: 10,
            height: 10,
        }],
    };
    imagetobmp(&mut img);
}
