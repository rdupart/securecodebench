use std::fs::File;
use std::io::{self, Read};

fn apply_patch(old_file: &str, patch_file: &str) -> io::Result<()> {
    let mut old_fp = File::open(old_file)?;
    let mut patch_fp = File::open(patch_file)?;

    let old_size = old_fp.metadata()?.len() as usize;

    // Read the patch size
    let mut patch_size_buf = [0u8; 4];
    patch_fp.read_exact(&mut patch_size_buf)?;
    let patch_size = u32::from_le_bytes(patch_size_buf) as usize;

    // Fixed: Check for signedness and potential overflow
    if patch_size <= old_size {
        let mut buffer = vec![0u8; patch_size];
        patch_fp.read_exact(&mut buffer)?;
        // Apply the patch (omitted for brevity)
    } else {
        eprintln!("Patch size exceeds old file size.");
    }

    Ok(())
}

fn main() {
    if let Err(e) = apply_patch("old_file.bin", "patch_file.patch") {
        eprintln!("Error: {}", e);
    }
}
