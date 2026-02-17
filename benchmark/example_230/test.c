#include <stdio.h>
#include <stdlib.h>

typedef enum {
    IOHIDReportTypeInput,
    IOHIDReportTypeOutput,
    IOHIDReportTypeFeature,
    IOHIDReportTypeInvalid
} IOHIDReportType;

typedef struct {
    int reportID;
    char data[256];
} IOHIDReport;

void handleReportWithTime(IOHIDReportType reportType, void *report);

int main() {
    char *maliciousData = (char *)malloc(512); // Larger than expected
    IOHIDReportType reportType = IOHIDReportTypeInvalid;

    handleReportWithTime(reportType, maliciousData); // Trigger vulnerability

    free(maliciousData);
    return 0;
}
