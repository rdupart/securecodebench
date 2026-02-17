module HdlcModule {
  class HdlcStruct {
    var tty: bool
    var flags: int

    constructor() {
      tty := false;
      flags := 0;
    }

    method release() 
      modifies this 
      ensures !this.tty 
    {
      if (tty) {
        tty := false; // Prevent further access
      }
    }

    method set_line_discipline(new_ldisc: int) 
      requires !this.tty // Ensure tty is false before setting
      modifies this 
      ensures this.flags == new_ldisc 
    {
      flags := new_ldisc; // Safe access
    }
  }
}
