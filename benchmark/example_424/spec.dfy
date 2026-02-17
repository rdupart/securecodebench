module JSValueModule {
  class JSValue {
    var value: int

    constructor(v: int)
      ensures value == v
    {
      value := v;
    }
  }

  method js_break_continue(context: JSValue?)
    requires context != null
    ensures context.value == old(context.value)
  {
    print "Continuing execution with value: ", context.value, "\n";
  }

  method main() {
    var context := new JSValue(42);
    js_break_continue(context);
  }
}
