module UseAfterFreeExample {
    class Object {
        var value: int

        constructor(v: int) {
            value := v;
        }
    }

    method SafeExample() {
        var obj := new Object(42);
        // Ensure obj is not null before accessing
        assert obj != null;
        print "Value: ", obj.value, "\n";

        // Simulate freeing the object
        obj := null; // Prevent use-after-free

        // Ensure obj is null after freeing
        assert obj == null;
    }
}
