module UseAfterFreeExample {
    class Object {
        var data: int

        constructor(d: int) {
            data := d;
        }
    }

    method UseAfterFree() {
        var obj := new Object(42);
        obj := null; // Simulate free

        // Ensure obj is null after "freeing"
        assert obj == null;

        // We cannot access obj.data here because obj is null
        // Uncommenting the following line would lead to a verification error
        // print obj.data;
    }
}
