#[derive(Debug)]
enum IOHIDReportType {
    Input,
    Output,
    Feature,
    Invalid,
}

struct IOHIDReport {
    report_id: i32,
    data: [u8; 256], // Fixed size buffer
}

fn handle_report_with_time(report_type: IOHIDReportType, report: Option<&IOHIDReport>) {
    if let IOHIDReportType::Invalid = report_type {
        if let Some(valid_report) = report {
            println!("Report ID: {}", valid_report.report_id);
            // Safely print data, ensuring we do not overflow
            let data_str = String::from_utf8_lossy(&valid_report.data);
            println!("Data: {}", &data_str[..std::cmp::min(data_str.len(), 255)]);
        }
    }
}

fn main() {
    let report = IOHIDReport { report_id: 1, data: *b"Test data" };
    let report_type = IOHIDReportType::Invalid;

    handle_report_with_time(report_type, Some(&report));
}
