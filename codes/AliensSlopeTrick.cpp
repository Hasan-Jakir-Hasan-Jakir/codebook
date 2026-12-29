/* Description:
 *   aliens: WQS binary search for convex min g(k).
 *     f(lam) -> {min_x(g(x)+lam*x), min argmin x} (tie-break
 *     to smallest count for collinear points). [lo, hi] must
 *     cover all g(x-1)-g(x); lo=0 gives min_{x<=k} g(x). For
 *     concave max h, pass {-max(h-lam*x), min_cnt} & negate.
 *   SlopeTrick: convex piecewise-linear f(x), integer slopes.
 *     min_f = min f(x), achieved on [top_l(), top_r()].
 * Usage: aliens(-C, C, k, f); SlopeTrick st; st.add_abs(x);
 *   st.shift(a, b); st.clear_left(); st.clear_right();
 *   st.merge(other); // f += other (empties other)
 * Time: aliens O(T_f log(hi-lo)); SlopeTrick O(log n) add,
 *   O(1) shift/clear, O(n log^2 n) merge, O(n log n) eval.
 * Space: O(1) aliens; O(ops) SlopeTrick. */
template<class F> ll aliens(ll lo, ll hi, ll k, F&& f) {
  while (lo < hi) {
    ll m = midpoint(lo, hi);
    f(m).second <= k ? hi = m : lo = m + 1;
  }
  return ll(f(lo).first - __int128(lo) * k);
}
struct SlopeTrick {
  ll min_f = 0, add_l = 0, add_r = 0;
  priority_queue<ll> L;
  priority_queue<ll, V<ll>, greater<ll>> R;
  void push_l(ll x) { L.push(x - add_l); }
  void push_r(ll x) { R.push(x - add_r); }
  ll top_l() const {
    return L.empty() ? LLONG_MIN : L.top() + add_l;
  }
  ll top_r() const {
    return R.empty() ? LLONG_MAX : R.top() + add_r;
  }
  ll pop_l() { ll x = top_l(); L.pop(); return x; }
  ll pop_r() { ll x = top_r(); R.pop(); return x; }
  void add_all(ll c) { min_f += c; }
  void add_left(ll a) { // f(x) += max(0, a - x)
    if (!R.empty() && a > top_r()) {
      ll r = pop_r(); min_f += a - r; push_r(a); a = r;
    }
    push_l(a);
  }
  void add_right(ll a) { // f(x) += max(0, x - a)
    if (!L.empty() && a < top_l()) {
      ll l = pop_l(); min_f += l - a; push_l(a); a = l;
    }
    push_r(a);
  }
  void add_abs(ll a) { add_left(a); add_right(a); }
  void clear_right() { R = {}; add_r = 0; }
  void clear_left() { L = {}; add_l = 0; }
  void shift(ll a, ll b) { // min_{x-b<=y<=x-a} f(y), a<=b
    if (!L.empty()) add_l += a;
    if (!R.empty()) add_r += b;
  }
  void merge(SlopeTrick& o) {
    if (sz(L) + sz(R) < sz(o.L) + sz(o.R)) swap(*this, o);
    while (!o.L.empty()) add_left(o.pop_l());
    while (!o.R.empty()) add_right(o.pop_r());
    min_f += o.min_f; o.min_f = o.add_l = o.add_r = 0;
  }
  ll eval(ll x) const { // O(n log n), non-destructive
    ll res = min_f; auto l = L; auto r = R;
    for (; !l.empty(); l.pop())
      if (ll v = l.top() + add_l; v > x) res += v - x;
    for (; !r.empty(); r.pop())
      if (ll v = r.top() + add_r; x > v) res += x - v;
    return res;
  }
};
