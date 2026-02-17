module IOHIDReportModule {
    datatype IOHIDReportType = Input | Output | Feature | Invalid

    class IOHIDReport {
        var reportID: int
        var data: array<int>

        constructor(reportID: int, data: array<int>)
            requires 0 <= reportID
            requires data.Length <= 256
        {
            this.reportID := reportID;
            this.data := data;
        }
    }

    method handleReportWithTime(reportType: IOHIDReportType, report: IOHIDReport)
        requires reportType != Invalid
        requires report.data.Length <= 256
        modifies report.data
    {
        print "Report ID: ", report.reportID;
        print "Data: ", report.data;
    }
}
