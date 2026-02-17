struct ContribRow {
    weights: Vec<f64>,
    left: usize,
    right: usize,
}

struct Result {
    contrib_row: Vec<ContribRow>,
}

fn p_filter(x: f64) -> f64 {
    x // Dummy filter function
}

fn fixed_function(res: &mut Result, u: usize, i_left: usize, i_right: usize, windows_size: usize, src_size: usize, d_center: f64) {
    let mut d_total_weight = 0.0;

    // Cut edge points to fit in filter window in case of spill-off
    if i_right - i_left + 1 > windows_size {
        if i_left < (src_size - 1) / 2 {
            // No action taken
        }
    }

    res.contrib_row[u].left = i_left;
    res.contrib_row[u].right = i_right;

    for i_src in i_left..=i_right {
        d_total_weight += {
            let weight_index = i_src - i_left;
            res.contrib_row[u].weights[weight_index] = p_filter(d_center - i_src as f64);
            res.contrib_row[u].weights[weight_index]
        };
    }
}
