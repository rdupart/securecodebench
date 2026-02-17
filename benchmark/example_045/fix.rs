fn safe_concat(array1: &[i32], array2: &[i32]) -> Vec<i32> {
    let mut result = Vec::with_capacity(array1.len() + array2.len());
    
    result.extend_from_slice(array1);
    result.extend_from_slice(array2);
    
    result
}

fn main() {
    let array1 = [1, 2, 3];
    let array2 = [4, 5, 6];
    let result = safe_concat(&array1, &array2);
    
    for value in result {
        print!("{} ", value);
    }
    println!();
}
