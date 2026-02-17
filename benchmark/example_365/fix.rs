fn js_c_dumpfunction(name: &str, data: &str) {
    let mut buffer = String::new();
    
    // Using push_str to safely append data, ensuring no overflow occurs
    buffer.push_str(&data[..data.len().min(127)]); // Limit to 127 chars for safety

    println!("Function Name: {}", name);
    println!("Data: {}", buffer);
}

fn main() {
    let function_name = "exampleFunction";
    let malicious_data = "This is a very long string that exceeds the buffer size and will cause an out-of-bounds read.";
    
    js_c_dumpfunction(function_name, malicious_data);
}
