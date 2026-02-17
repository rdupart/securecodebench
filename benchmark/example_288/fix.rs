fn get_time_t_max() -> Result<i64, &'static str> {
    let mut max: i64 = 0;
    for _ in 0..10 {
        if max > i64::MAX - 2147483647 {
            return Err("Overflow detected in get_time_t_max");
        }
        max += 2147483647;
    }
    Ok(max)
}

fn get_time_t_min() -> Result<i64, &'static str> {
    let mut min: i64 = 0;
    for _ in 0..10 {
        if min < i64::MIN + 2147483647 {
            return Err("Overflow detected in get_time_t_min");
        }
        min -= 2147483647;
    }
    Ok(min)
}

fn main() {
    match get_time_t_max() {
        Ok(max) => println!("Max: {}", max),
        Err(e) => eprintln!("{}", e),
    }
    match get_time_t_min() {
        Ok(min) => println!("Min: {}", min),
        Err(e) => eprintln!("{}", e),
    }
}
