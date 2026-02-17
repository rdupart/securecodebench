module WDDXFix {
  class Entry {
    var data: int // 0 represents IS_UNDEF
  }

  class Stack {
    var top: int
    var done: bool
  }

  method FixedFunction(ent1: Entry?, stack: Stack)
    requires stack.top >= 0
    modifies stack
    // If no relevant change is needed (either ent1 is null or its data isn’t 0), then the stack remains unchanged.
    ensures (ent1 == null || ent1.data != 0) ==> (stack.top == old(stack.top) && stack.done == old(stack.done))
    // If ent1 is not null and its data is 0 and there is enough room on the stack,
    // then the top is decremented and the done flag remains unchanged.
    ensures (ent1 != null && ent1.data == 0 && old(stack.top) > 1) ==> (stack.top == old(stack.top) - 1 && stack.done == old(stack.done))
    // Otherwise, if there isn’t enough room in the stack, the done flag is set to true and top remains the same.
    ensures (ent1 != null && ent1.data == 0 && old(stack.top) <= 1) ==> (stack.top == old(stack.top) && stack.done)
  {
    if ent1 != null && ent1.data == 0 {
      if stack.top > 1 {
        stack.top := stack.top - 1;
      } else {
        stack.done := true;
      }
    }
  }
}
