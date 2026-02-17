#include <stdio.h>
#include <string.h>

typedef struct {
    double gps_altitude;
} GPSInfo;

void ProcessGpsInfo(GPSInfo *info, const char *tag) {
    if (strcmp(tag, "TAG_GPS_ALT") == 0) {
        char buffer[100];
        sprintf(buffer, "GPS Altitude: %f", info->gps_altitude); // Vulnerable line
        printf("%s\n", buffer);
    }
}

int main() {
    GPSInfo info;
    info.gps_altitude = 123.456; // Example altitude
    ProcessGpsInfo(&info, "TAG_GPS_ALT");
    return 0;
}
