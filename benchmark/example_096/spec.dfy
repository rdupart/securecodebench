module UseAfterFreeExample {
    class Object {
        var value: int

        constructor(v: int) {
            value := v;
        }
    }

    method FixedExample() {
        var obj := new Object(42);
        // Ensure that obj is not used after it is freed
        print obj.value;

        // Simulate freeing the object
        obj := null; // Prevent use-after-free
    }
}
