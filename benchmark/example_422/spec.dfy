module SystemUIActivityModule {
    class SystemUIActivity {
        var id: int
        var name: string

        constructor(i: int, n: string) {
            id := i;
            name := n;
        }
    }

    method StartActivity(activity: SystemUIActivity?)
        requires activity != null
    {
        print "Starting activity: " + activity.name;
    }

    method TriggerCrash() {
        var activity: SystemUIActivity? := null; // Simulating external access
        if activity == null {
            print "Error: Attempted to start a NULL activity.";
            return;
        }
        StartActivity(activity);
    }
}
