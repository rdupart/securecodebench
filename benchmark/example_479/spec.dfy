module Ne2000Module {
  class Ne2000 {
    const NE2000_IOPORT_BASE: int := 768
    const NE2000_BUFFER_SIZE: int := 256

    var ne2000_buffer: array<int>

    predicate ValidPort(port: int)
      reads this
    {
      NE2000_IOPORT_BASE <= port < NE2000_IOPORT_BASE + NE2000_BUFFER_SIZE
    }

    predicate Valid()
      reads this
    {
      ne2000_buffer.Length == NE2000_BUFFER_SIZE
    }

    constructor ()
      ensures Valid()
    {
      ne2000_buffer := new int[NE2000_BUFFER_SIZE];
    }

    method ioport_write(port: int, value: int)
      requires Valid()
      requires ValidPort(port)
      modifies ne2000_buffer
      ensures ne2000_buffer[port - NE2000_IOPORT_BASE] == value
    {
      ne2000_buffer[port - NE2000_IOPORT_BASE] := value;
    }

    method ioport_read(port: int) returns (value: int)
      requires Valid()
      requires ValidPort(port)
      ensures value == ne2000_buffer[port - NE2000_IOPORT_BASE]
    {
      value := ne2000_buffer[port - NE2000_IOPORT_BASE];
    }
  }
}
