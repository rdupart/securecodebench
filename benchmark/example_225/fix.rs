struct ArrayStruct {
    data: Vec<i32>,
    arraybound: usize,
}

fn unpack_core(p_ie: &mut ArrayStruct) {
    let mut count_offset = 0;

    for i in 0..10 {
        if count_offset < p_ie.arraybound { // Boundary check
            p_ie.data[count_offset] = i;
            count_offset += 1;
        } else {
            break; // Exit if we reach the boundary
        }
    }
}

fn main() {
    let mut arr = ArrayStruct {
        data: vec![0; 10], // Initialize with a fixed size
        arraybound: 10,
    };

    unpack_core(&mut arr);
}
