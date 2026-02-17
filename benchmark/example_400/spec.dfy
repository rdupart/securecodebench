module CertificateCheck {
    method Check(serial_number: seq<char>) 
        requires |serial_number| >= 0
        ensures |serial_number| == 0 || |serial_number| > 0
    {
        var length := |serial_number|;

        if length == 0 {
            return; // Prevent underflow
        }

        // Simulate processing with a buffer
        var buffer := new char[length];
    }
}
