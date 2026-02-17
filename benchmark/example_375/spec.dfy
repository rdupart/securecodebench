module CUPS_Security {
    class PrintJob {
        var job_id: int
    }

    class PrintQueue {
        var jobs: seq<PrintJob>
        var job_count: int

        constructor(jobs: seq<PrintJob>, job_count: int) 
            requires 0 <= job_count <= |jobs|
            ensures this.jobs == jobs
            ensures this.job_count == job_count
        {
            this.jobs := jobs;
            this.job_count := job_count;
        }

        method cupsdDoSelect() 
            requires 0 <= job_count <= |jobs|
            modifies this
            ensures 0 <= job_count <= |jobs|
        {
            var i := 0;
            while i < job_count
                invariant 0 <= i <= job_count
                invariant 0 <= job_count <= |jobs|
            {
                if i == 5 {
                    job_count := i; // Adjust job count to prevent further access
                    return;
                }
                i := i + 1;
            }
        }
    }
}
