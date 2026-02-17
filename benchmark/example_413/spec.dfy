module WDDXFix {
  class Stack {
    var top: int
    var done: bool

    constructor(t: int, d: bool) {
      top := t;
      done := d;
    }
  }

  class Entry {
    var data: int

    constructor(d: int) {
      data := d;
    }
  }

  method FixedFunction(stack: Stack, ent1: Entry?)
    requires stack.top > 0
    requires ent1 != null
    modifies stack
    ensures old(stack.top) > 1 ==> stack.top == old(stack.top) - 1
    ensures old(stack.top) > 1 ==> stack.done == false
    ensures old(stack.top) <= 1 ==> stack.top == old(stack.top)
    ensures old(stack.top) <= 1 ==> stack.done == true
  {
    if (stack.top > 1) {
      stack.top := stack.top - 1;
      stack.done := false;
    } else {
      stack.done := true;
    }
  }
}
