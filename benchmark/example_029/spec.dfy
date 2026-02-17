module PPTPUserList {
    method formSetPPTPUserList(userList: seq<char>) returns (users: array<seq<char>>)
        requires |userList| <= 32
        ensures users.Length == 10
        ensures forall j :: 0 <= j < users.Length ==> |users[j]| <= 32
    {
        users := new seq<char>[10];
        var user := userList[..|userList|];

        var i := 0;
        while (i < 10)
            invariant 0 <= i <= 10
            invariant forall j :: 0 <= j < i ==> |users[j]| <= 32
        {
            users[i] := user;
            i := i + 1;
        }
    }
}
