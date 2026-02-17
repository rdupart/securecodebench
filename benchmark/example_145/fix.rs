use std::io::{self, Read};

#[derive(Debug)]
struct ChunkInfo {
    offset: i32,
}

fn gd2_compressed(fmt: i32) -> bool {
    fmt == 1 // Simulated condition for compression
}

fn gd_get_int<R: Read>(reader: &mut R) -> io::Result<i32> {
    let mut buffer = String::new();
    reader.read_to_string(&mut buffer)?;
    buffer.trim().parse::<i32>().map_err(|_| io::Error::new(io::ErrorKind::InvalidData, "Parse error"))
}

fn fixed_function(fmt: i32, ncx: i32, ncy: i32, reader: &mut dyn Read) -> io::Result<()> {
    if gd2_compressed(fmt) {
        let nc = ncx * ncy;
        let sidx = std::mem::size_of::<ChunkInfo>() * nc as usize;
        if sidx == 0 {
            return Err(io::Error::new(io::ErrorKind::Other, "Invalid size"));
        }
        let mut cidx: Vec<ChunkInfo> = vec![ChunkInfo { offset: 0 }; nc as usize];

        for i in 0..nc {
            cidx[i as usize].offset = gd_get_int(reader)?;
        }
    }
    Ok(())
}
