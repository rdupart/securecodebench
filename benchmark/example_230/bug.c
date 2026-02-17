#include <stdio.h>
#include <stdlib.h>

typedef enum {
    IOHIDReportTypeInput,
    IOHIDReportTypeOutput,
    IOHIDReportTypeFeature,
    IOHIDReportTypeInvalid // Invalid type for testing
} IOHIDReportType;

typedef struct {
    int reportID;
    char data[256]; // Fixed size buffer
} IOHIDReport;

void handleReportWithTime(IOHIDReportType reportType, void *report) {
    if (reportType == IOHIDReportTypeInvalid) {
        // Incorrect cast leading to out-of-bounds read
        IOHIDReport *invalidReport = (IOHIDReport *)report;
        printf("Report ID: %d\n", invalidReport->reportID);
        // Potential out-of-bounds access
        printf("Data: %s\n", invalidReport->data);
    }
}

int main() {
    char *maliciousData = (char *)malloc(512); // Larger than expected
    IOHIDReportType reportType = IOHIDReportTypeInvalid;
    
    handleReportWithTime(reportType, maliciousData);
    
    free(maliciousData);
    return 0;
}
