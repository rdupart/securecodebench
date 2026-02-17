struct MP4Atom {
    size: u32,
    atom_type: u32,
}

fn parse_mp4_atom(atom_size: u32) {
    if atom_size < 8 {
        eprintln!("Invalid atom size: {}", atom_size);
        return;
    }
    let atom_size_adjusted = atom_size - 8;
    let atom = MP4Atom {
        size: atom_size,
        atom_type: 0, // Example type
    };
    println!("Parsed atom of size: {}", atom.size);
}

fn main() {
    let atom_size: u32 = 4; // Simulate a small size that would have caused underflow
    parse_mp4_atom(atom_size);
}
