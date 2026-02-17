module VulnerabilityExample {

  predicate ValidFieldSize(fs: int)
    reads {}
  {
    0 <= fs <= 1024
  }

  class Record {
    var record_type: int
    var field_size: int
    var data: array<int>

    constructor(rt: int, fs: int, d: array<int>)
      requires ValidFieldSize(fs)
      requires d.Length == fs
      ensures record_type == rt
      ensures field_size == fs
      ensures data == d
    {
      record_type := rt;
      field_size := fs;
      data := d;
    }
  }

  method ParseRecord(record: Record)
    requires ValidFieldSize(record.field_size)
    ensures ValidFieldSize(record.field_size)
  {
    if record.record_type == 0x49 {
      var buffer := new int[record.field_size];
      assert buffer.Length == record.field_size;
      assert buffer.Length <= 1024;
    }
  }
}
