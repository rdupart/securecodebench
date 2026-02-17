struct SkCanvas {
    width: i32,
    height: i32,
    canvas: Option<Box<[u8; 100]>>, // Use Option to manage memory safely
}

fn process_document(doc: Option<&str>) {
    let mut canvas = SkCanvas {
        width: 0,
        height: 0,
        canvas: Some(Box::new([0; 100])), // Allocate canvas memory
    };

    // Simulate processing the document
    if doc.is_some() {
        // Free the canvas by setting it to None
        canvas.canvas = None; // Prevent use-after-free
    }

    // Check if canvas is not freed before using it
    if let Some(_) = canvas.canvas {
        println!("Canvas width: {}", canvas.width); // Safe usage
    }
}

fn main() {
    process_document(Some("example.odt"));
}
