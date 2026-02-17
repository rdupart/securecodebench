#include <stdio.h>
#include <glib.h>

// Simulated job structure
typedef struct {
    // Job-related fields
} ExoJob;

// Simulated function to get display name
const char* g_file_info_get_display_name(void* info) {
    return "example%file.txt"; // Simulated filename with format characters
}

// Simulated function to log job info message
void exo_job_info_message(ExoJob* job, const char* message) {
    printf(message); // Vulnerable: format string issue
}

void trigger_vulnerability() {
    ExoJob job;
    void* info = NULL; // Placeholder for file info
    exo_job_info_message(&job, g_file_info_get_display_name(info)); // Trigger vulnerability
}

int main() {
    trigger_vulnerability();
    return 0;
}
