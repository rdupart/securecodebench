struct FEBlend {
    inputs: Vec<i32>,
}

impl FEBlend {
    fn apply(&self) -> Vec<i32> {
        let mut output = vec![0; self.inputs.len()]; // Allocate output with correct size
        for i in 0..self.inputs.len() {
            output[i] = self.inputs[i];
        }
        output
    }
}

fn main() {
    let blend = FEBlend {
        inputs: vec![0, 1, 2, 3, 4],
    };
    let _output = blend.apply();
}
