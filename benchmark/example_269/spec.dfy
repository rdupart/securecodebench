module AudioDeviceModule {
  class AudioDevice {
    var buffer: array?<int>

    constructor()
      ensures buffer != null
    {
      buffer := new int[1024];
    }

    method CloseAudioDevice()
      requires buffer != null
      ensures buffer == null
      modifies this
    {
      buffer := null;
    }
  }

  method OpenAudioDevice() returns (device: AudioDevice)
    ensures device.buffer != null
    ensures fresh(device)
  {
    device := new AudioDevice();
  }
}
