struct PngChunk {
    length: usize,
    chunk_type: u32,
    data: Vec<u8>,
}

const PNG_SCAL_CHUNK: u32 = 0x7363616C; // 'sCAL'

fn png_handle_scal(chunk: &PngChunk) {
    if chunk.chunk_type != PNG_SCAL_CHUNK {
        return; // Not a sCAL chunk
    }

    // Validate the length before reading
    if chunk.length < std::mem::size_of::<u32>() * 2 + 10 {
        eprintln!("Invalid sCAL chunk length");
        return; // Prevent unsafe read
    }

    let unit = &chunk.data[..10];
    let width = u32::from_le_bytes(chunk.data[10..14].try_into().unwrap());
    let height = u32::from_le_bytes(chunk.data[14..18].try_into().unwrap());

    println!("Unit: {:?}, Width: {}, Height: {}", unit, width, height);
}

fn main() {
    // Simulate a crafted PNG chunk
    let chunk = PngChunk {
        length: 20,
        chunk_type: PNG_SCAL_CHUNK,
        data: vec![0; 20], // Initialize memory
    };

    png_handle_scal(&chunk);
}
