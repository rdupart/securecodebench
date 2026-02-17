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
    char data[256]; // Fixed size buffer
} IOHIDReport;

void handleReportWithTime(IOHIDReportType reportType, void *report) {
    if (reportType == IOHIDReportTypeInvalid) {
        // Properly check the report type before casting
        if (report != NULL) {
            IOHIDReport *validReport = (IOHIDReport *)report;
            printf("Report ID: %d\n", validReport->reportID);
            // Ensure we do not read beyond the buffer size
            printf("Data: %.255s\n", validReport->data); // Limit output to prevent overflow
        }
    }
}

int main() {
    IOHIDReport report = {1, "Test data"};
    IOHIDReportType reportType = IOHIDReportTypeInvalid;
    
    handleReportWithTime(reportType, &report);
    
    return 0;
}
