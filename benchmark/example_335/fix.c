#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double gps_altitude;
} GPSInfo;

void ProcessGpsInfo(GPSInfo *info, const char *tag, const char *value) {
    if (strcmp(tag, "TAG_GPS_ALT") == 0) {
        // Fixed sprintf usage with correct format specifier
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "GPS Altitude: %.6f", info->gps_altitude); // Safe usage
        printf("%s\n", buffer);
    }
}

int main() {
    GPSInfo info;
    info.gps_altitude = 123.456; // Example altitude
    ProcessGpsInfo(&info, "TAG_GPS_ALT", "some_value");
    return 0;
}
