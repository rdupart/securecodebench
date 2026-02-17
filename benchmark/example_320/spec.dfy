module QdiscModule {
  class Qdisc {
    var flags: bv32
  }

  method qdisc_notify(q: Qdisc?)
    requires q == null || (q.flags & 1) != 0
    ensures q == null || (q.flags & 1) != 0
  {
    if q != null && (q.flags & 1) != 0 {
      tc_fill_qdisc(q);
    } else {
      print "Attempted to notify a NULL or non-builtin Qdisc";
    }
  }

  method tc_fill_qdisc(q: Qdisc)
  {
    // Simulated function body - q is guaranteed non-null by caller.
  }
}
