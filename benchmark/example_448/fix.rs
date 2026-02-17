fn ff_dwt_decode(levels: usize, data: &[i32]) -> Vec<i32> {
    if levels < 1 || levels > data.len() {
        return vec![]; // Validate levels against data size
    }

    let mut output = vec![0; data.len()];

    for (i, &value) in data.iter().enumerate() {
        output[i] = value;
        for _ in 0..levels {
            output[i] += value; // Safe access now
        }
    }

    output
}

fn main() {
    let data = vec![1, 2, 3, 4, 5];
    let _result = ff_dwt_decode(3, &data); // Valid call
}
