fn tiff_write_directory_tag_long_long_8_array(ma: &[i32]) {
    // Safe iteration over the slice
    for &value in ma.iter() {
        println!("{}", value);
    }
}

fn main() {
    let ma = vec![0, 1, 2, 3, 4]; // Vector of integers
    tiff_write_directory_tag_long_long_8_array(&ma); // Pass reference to the vector
}
