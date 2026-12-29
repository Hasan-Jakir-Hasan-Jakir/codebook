/* Description: Monotonic deque for sliding-window min/max
 * (default min; greater<> for max), fixed-width helper, and
 * two-stack queue (SWAG) for associative (not necessarily
 * commutative or idempotent) queries without an identity.
 * Usage:
 *  MonoQueue<ll> mq; mq.push(x); mq.pop(); mq.get();
 *  auto mn = slidingWindow(a, k); // greater<> for max
 *  auto op = [](ll x, ll y) { return gcd(x, y); };
 *  SWAG<ll, decltype(op)> sw(op); // default op: plus<T>
 *  sw.push(x); sw.pop(); sw.query(); // non-empty
 * Time: O(1) amortized push/pop, O(1) query. Space: O(N). */
template<class T, class Cmp = less<T>>
struct MonoQueue {
  deque<pair<T, ll>> d;
  Cmp cmp;
  ll l = 0, r = 0;
  MonoQueue(Cmp c = {}) : cmp(std::move(c)) {}
  bool empty() const { return l == r; }
  int size() const { return int(r - l); }
  void clear() { d.clear(); l = r = 0; }
  void push(T x) {
    while (!d.empty() && !cmp(d.back().first, x)) d.pop_back();
    d.emplace_back(std::move(x), r++);
  }
  void pop() { if (d.front().second == l++) d.pop_front(); }
  const T &get() const { return d.front().first; }
};
template<class T, class Cmp = less<T>>
V<T> slidingWindow(const V<T> &a, int k, Cmp cmp = {}) {
  int n = sz(a);
  if (k <= 0 || k > n) return {};
  V<T> res; res.reserve(n - k + 1);
  MonoQueue<T, Cmp> mq(std::move(cmp));
  rep(i, 0, n) {
    mq.push(a[i]);
    if (i >= k) mq.pop();
    if (i >= k - 1) res.push_back(mq.get());
  }
  return res;
}
template<class T, class F = plus<T>>
struct SWAG {
  V<T> f;
  V<pair<T, T>> b;
  F op;
  SWAG(F g = {}) : op(std::move(g)) {}
  bool empty() const { return f.empty() && b.empty(); }
  int size() const { return int(f.size() + b.size()); }
  void clear() { f.clear(); b.clear(); }
  void push(T x) {
    T y = b.empty() ? x : op(b.back().second, x);
    b.emplace_back(std::move(x), std::move(y));
  }
  void pop() {
    if (f.empty()) {
      f.reserve(b.size());
      while (!b.empty()) {
        T x = std::move(b.back().first); b.pop_back();
        f.push_back(f.empty() ? std::move(x)
                              : op(x, f.back()));
    }}
    f.pop_back();
  }
  T query() const {
    if (f.empty()) return b.back().second;
    if (b.empty()) return f.back();
    return op(f.back(), b.back().second);
}};
