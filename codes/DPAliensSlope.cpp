// Aliens Trick (WQS binary search) for convex f(k) minimization.
// solve_pen(pen) returns {min_x (f(x) + pen * x), largest optimal x}.
template <class SolvePenalty>
i64 aliens_trick(int k, i64 lo, i64 hi, SolvePenalty&& solve_pen) {
  i64 best_pen = lo;
  while (lo <= hi) {
    i64 mid = lo + ((hi - lo) >> 1);
    auto [val, cnt] = solve_pen(mid);
    if (cnt >= k) {
      best_pen = mid;
      lo = mid + 1;
    } else {
      hi = mid - 1;
    }
  }
  return solve_pen(best_pen).first - best_pen * k;
}

struct SlopeTrick {
  i64 min_f = 0, shift_L = 0, shift_R = 0;
  priority_queue<i64> L;
  priority_queue<i64, v64, greater<i64>> R;

  i64 query_min() const { return min_f; }

  a64_2 min_range() const {
    return {L.empty() ? -INF : L.top() + shift_L,
            R.empty() ? INF : R.top() + shift_R};
  }

  void add_const(i64 c) { min_f += c; }

  void add_x_minus_a(i64 a) {
    if (L.empty() || a >= L.top() + shift_L) {
      R.push(a - shift_R);
    } else {
      L.push(a - shift_L);
      i64 top = L.top() + shift_L;
      L.pop();
      R.push(top - shift_R);
      min_f += top - a;
    }
  }

  void add_a_minus_x(i64 a) {
    if (R.empty() || a <= R.top() + shift_R) {
      L.push(a - shift_L);
    } else {
      R.push(a - shift_R);
      i64 top = R.top() + shift_R;
      R.pop();
      L.push(top - shift_L);
      min_f += a - top;
    }
  }

  void add_abs(i64 a) {
    add_x_minus_a(a);
    add_a_minus_x(a);
  }

  void clear_right() {
    while (!R.empty()) R.pop();
  }
  void clear_left() {
    while (!L.empty()) L.pop();
  }

  // g(x) = min_{t in [x - b, x - a]} f(t), requires a <= b.
  void shift(i64 a, i64 b) {
    shift_L += a;
    shift_R += b;
  }

  void merge(SlopeTrick& o) {
    if (L.size() + R.size() < o.L.size() + o.R.size()) swap(*this, o);
    min_f += o.min_f;
    while (!o.L.empty()) {
      add_a_minus_x(o.L.top() + o.shift_L);
      o.L.pop();
    }
    while (!o.R.empty()) {
      add_x_minus_a(o.R.top() + o.shift_R);
      o.R.pop();
    }
  }
};
