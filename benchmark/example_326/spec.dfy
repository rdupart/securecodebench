module HIDDeviceModule {
    datatype Option<T> = None | Some(value: T)

    class HIDDevice {
        var data: Option<int>

        constructor(d: Option<int>) {
            data := d;
        }

        method ProcessDevice() {
            match data
            case None =>
                print "Error: Device data is NULL";
            case Some(d) =>
                print "Device data: ", d;
        }
    }

    method Main() {
        var device := new HIDDevice(None);
        device.ProcessDevice(); // Safely handled
    }
}
