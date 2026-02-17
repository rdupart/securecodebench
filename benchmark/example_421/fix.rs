struct ImageComponent {
    data: Option<Vec<u8>>,
    width: usize,
    height: usize,
}

struct Image {
    num_components: usize,
    comps: Vec<ImageComponent>,
}

fn imagetopnm(image: &Image) {
    for (compno, comp) in image.comps.iter().enumerate() {
        match &comp.data {
            Some(data) => {
                // Process image data
                println!("Processing component {}", compno);
            }
            None => {
                eprintln!("Error: Component {} data is None", compno);
                continue; // Skip processing this component
            }
        }
    }
}

fn main() {
    let mut image = Image {
        num_components: 2,
        comps: vec![
            ImageComponent { data: None, width: 100, height: 100 },
            ImageComponent { data: None, width: 100, height: 100 },
        ],
    };

    imagetopnm(&image);
}
