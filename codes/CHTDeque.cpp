// Slopes: non-increasing (MIN_QUERY=true) or non-decreasing (MIN_QUERY=false).
template <bool MIN_QUERY = true>
struct MonoCHT {
  using i128 = __int128_t;
  deque<a64_2> dq;

  static i128 eval(const a64_2& l, i64 x) {
    return static_cast<i128>(l[0]) * x + l[1];
  }

  static bool bad(const a64_2& l1, const a64_2& l2, const a64_2& l3) {
    return static_cast<i128>(l2[1] - l1[1]) * (l2[0] - l3[0]) >=
           static_cast<i128>(l3[1] - l2[1]) * (l1[0] - l2[0]);
  }

  void add_line(i64 m, i64 b) {
    if constexpr (!MIN_QUERY) m = -m, b = -b;
    while (!dq.empty() && dq.back()[0] == m) {
      if (b >= dq.back()[1]) return;
      dq.pop_back();
    }
    a64_2 nw{m, b};
    while (dq.size() >= 2 && bad(dq[dq.size() - 2], dq.back(), nw)) {
      dq.pop_back();
    }
    dq.push_back(nw);
  }

  // Amortized O(1) for non-decreasing x.
  i64 query(i64 x) {
    while (dq.size() >= 2 && eval(dq[0], x) >= eval(dq[1], x)) dq.pop_front();
    i128 v = eval(dq[0], x);
    return static_cast<i64>(MIN_QUERY ? v : -v);
  }

  // Arbitrary x in O(log N).
  i64 query_bs(i64 x) const {
    int lo = 0, hi = static_cast<int>(dq.size()) - 1;
    while (lo < hi) {
      int mid = (lo + hi) >> 1;
      if (eval(dq[mid], x) >= eval(dq[mid + 1], x)) lo = mid + 1;
      else hi = mid;
    }
    i128 v = eval(dq[lo], x);
    return static_cast<i64>(MIN_QUERY ? v : -v);
  }
};
