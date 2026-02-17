module AudioEffects {

  class AudioEffectsCmd {
    var command_id: int
    var data: seq<int>

    constructor(id: int, d: seq<int>)
      ensures command_id == id
      ensures data == d
    {
      command_id := id;
      data := d;
    }
  }

  class AudioEffectsIoctl {
    static const MAX_COMMANDS: int := 10
    var num_commands: int
    var commands: seq<AudioEffectsCmd>

    constructor(cmds: seq<AudioEffectsCmd>)
      requires 0 <= |cmds| <= MAX_COMMANDS
      ensures num_commands == |cmds|
      ensures commands == cmds
    {
      num_commands := |cmds|;
      commands := cmds;
    }
  }

  predicate ValidIoctl(io: AudioEffectsIoctl)
    reads io
  {
    0 <= io.num_commands <= AudioEffectsIoctl.MAX_COMMANDS
    && |io.commands| == io.num_commands
  }

  method ProcessCommands(ioctl_data: AudioEffectsIoctl)
    requires ValidIoctl(ioctl_data)
    ensures ValidIoctl(ioctl_data)
  {
    // No processing needed for the bounds-safety specification.
  }
}
