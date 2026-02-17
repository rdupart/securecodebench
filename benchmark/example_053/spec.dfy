module DirFileProcessor {
    const MAX_FILENAME_SIZE: int := 1024 * 1024

    method ProcessDirFile(filename: string) returns (result: bool)
        requires filename != ""
        ensures result ==> |filename| < MAX_FILENAME_SIZE
        ensures !result ==> |filename| >= MAX_FILENAME_SIZE
    {
        if |filename| < MAX_FILENAME_SIZE {
            result := true;
        } else {
            result := false;
        }
    }
}
