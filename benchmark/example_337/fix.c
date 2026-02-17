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
void exo_job_info_message(ExoJob* job, const char* format, const char* message) {
    printf(format, message); // Fixed: safe format string
}

void update_progress_info(ExoJob* job, void* info) {
    /* update progress information */
    exo_job_info_message(job, "%s", g_file_info_get_display_name(info));
}

int main() {
    ExoJob job;
    void* info = NULL; // Placeholder for file info
    update_progress_info(&job, info);
    return 0;
}
