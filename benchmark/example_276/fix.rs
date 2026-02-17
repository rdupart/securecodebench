struct Partition {
    partition_id: usize,
    name: String,
}

const MAX_PARTITIONS: usize = 100;
struct VolumeManager {
    partitions: Vec<Partition>,
}

impl VolumeManager {
    fn new() -> Self {
        VolumeManager {
            partitions: Vec::new(),
        }
    }

    fn handle_partition_added(&mut self, index: isize, name: &str) {
        if index >= 0 && (index as usize) < MAX_PARTITIONS {
            let partition = Partition {
                partition_id: index as usize,
                name: name.to_string(),
            };
            self.partitions.push(partition);
        } else {
            println!("Invalid partition index: {}", index);
        }
    }
}

fn main() {
    let mut vm = VolumeManager::new();
    vm.handle_partition_added(-1, "NewPartition");
    println!("Partition count: {}", vm.partitions.len());
}
