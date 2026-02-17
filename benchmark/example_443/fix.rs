fn fixed_function(fill_string: &str, width: i32, precision: i32, scientific: bool, shortest: bool) {
    if scientific && shortest {
        eprintln!("Cannot select both scientific and shortest notation");
        return;
    }

    let mut format = String::from("%");
    if !fill_string.is_empty() {
        match fill_string.chars().next().unwrap() {
            ' ' | '+' | '-' | '0' | '#' => {
                format.push_str(fill_string);
            },
            _ => {
                eprintln!("Fill argument not supported: \"{}\"", fill_string);
                return;
            },
        }
    }
    if width > -1 {
        format.push_str(&width.to_string());
    }
    if precision > -1 {
        format.push_str(&format!(".{}", precision));
    }
    println!("Format: {}", format);
}

fn main() {
    fixed_function("0", 10, 2, false, false);
}
