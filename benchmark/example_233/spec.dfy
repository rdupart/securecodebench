module ProcessArray {
  method ProcessArray(count: int) returns (arr: array<int>)
    requires 0 <= count && count <= 10
    ensures arr.Length == 10
    ensures forall i :: 0 <= i < count ==> arr[i] == i
    ensures forall i :: count <= i < 10 ==> arr[i] == 0
  {
    arr := new int[10](i => if i < count then i else 0);
  }
}
