fn cavs_idct8_add_c(block: &[i16; 64], dest: &mut [i16], stride: usize) {
    if dest.len() < stride * 8 {
        return; // Ensure dest has enough space
    }

    for i in 0..8 {
        for j in 0..8 {
            dest[i * stride + j] += block[i * 8 + j];
        }
    }
}

fn main() {
    let block: [i16; 64] = [0; 64]; // 8x8 block initialized to zero
    let mut dest: Vec<i16> = vec![0; 100]; // larger destination
    let stride = 10; // stride larger than 8

    // Call the fixed function
    cavs_idct8_add_c(&block, &mut dest, stride);
}
