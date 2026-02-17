module VolumeManager {
  class Partition {
    var partition_id: int
    var name: string

    constructor(id: int, n: string)
      ensures partition_id == id
      ensures name == n
    {
      partition_id := id;
      name := n;
    }
  }

  class PartitionManager {
    var partitions: array<Partition?>

    constructor()
      ensures partitions.Length == 100
    {
      // Array initially contains only null references.
      partitions := new Partition?[100](i => null as Partition?);
    }

    method handlePartitionAdded(index: int, name: string)
      requires 0 <= index < partitions.Length
      modifies partitions
      ensures partitions[index] != null
    {
      var newPartition := new Partition(index, name);
      partitions[index] := newPartition;
    }
  }
}
