module SpsDevice {
  class Sps {
    var log_buffer: bool
    var debugfs_dir: bool

    constructor() 
      ensures log_buffer == false && debugfs_dir == false
    {
      log_buffer := false;
      debugfs_dir := false;
    }

    method FreeLogBuffer() 
      modifies this
      ensures !log_buffer
    {
      if log_buffer {
        log_buffer := false; // Simulate freeing the buffer
      }
    }

    method Init() returns (result: bool)
      modifies this
      ensures result == (log_buffer && debugfs_dir)
    {
      log_buffer := true; // Simulate allocation
      debugfs_dir := true; // Simulate successful creation
      result := true;
    }

    method Exit() 
      modifies this
      ensures !log_buffer && !debugfs_dir
    {
      FreeLogBuffer();
      debugfs_dir := false; // Simulate removing debugfs directory
    }
  }
}
