struct Array {
    data: Vec<i32>,
}

fn process_array(arr: &Array) {
    for &value in &arr.data {
        println!("{}", value);
    }
}

fn main() {
    let arr = Array {
        data: vec![0, 1, 2, 3, 4],
    };
    process_array(&arr);
}
