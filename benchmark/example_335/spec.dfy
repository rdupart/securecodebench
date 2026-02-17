module GPSInfoModule {
    class GPSInfo {
        var gps_altitude: real

        constructor(altitude: real) 
            requires altitude >= 0.0
            ensures gps_altitude == altitude
        {
            gps_altitude := altitude;
        }

        method ProcessGpsInfo(tag: string)
            requires tag == "TAG_GPS_ALT"
            ensures true // No specific postcondition needed
        {
            // Ensure that the altitude is printed correctly
            print("GPS Altitude: ", gps_altitude);
        }
    }

    method Main() 
        ensures true // No specific postcondition needed
    {
        var info := new GPSInfo(123.456);
        info.ProcessGpsInfo("TAG_GPS_ALT");
    }
}
