module GPUResourceModule {
    class GPUResource {
        var data: bool

        constructor() {
            data := false;
        }

        method Allocate()
            modifies this
            ensures data
        {
            data := true; // Simulate allocation
        }

        method Free()
            modifies this
            ensures !data
        {
            if data {
                data := false; // Prevent double free
            }
        }

        method Process()
            requires data
        {
            print "Processing data\n";
        }
    }

    method Main() {
        var resource := new GPUResource();
        resource.Allocate();
        resource.Process();
        resource.Free(); // Safe free
    }
}
