struct Matrix {
    a: [[f32; 3]; 3],
}

struct Transform {
    matrix: Option<Box<Matrix>>,
}

impl Transform {
    fn apply_transform(&self) {
        if let Some(ref m) = self.matrix {
            println!("Applying transform with matrix values: {}", m.a[0][0]);
        } else {
            println!("Transform matrix is not valid!");
        }
    }

    fn free_transform(&mut self) {
        self.matrix = None; // Prevents use-after-free
    }
}

fn main() {
    let mut t = Transform {
        matrix: Some(Box::new(Matrix { a: [[1.0; 3]; 3] })),
    };

    // Freeing the transform object
    t.free_transform();

    // Safe: apply_transform checks if the matrix is valid
    t.apply_transform();
}
