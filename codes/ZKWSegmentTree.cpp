/* Description: Iterative (ZKW) lazy segment tree on [l, r).
 * Supports non-commutative monoids and lazy tags.
 * Usage: ZKWSegTree<> st(n); // or ZKWSegTree<M> st(vec)
 * st.set(p, x); st.get(p); st.update(l, r, f); st.query(l, r);
 * Time: O(N) build, O(\log N) update/query. Space: O(N). */
struct AddSum {
  struct S { ll v = 0; int len = 1; };
  using F = ll;
  static S e() { return {0, 0}; }
  static F id() { return 0; }
  static S op(S a, S b) { return {a.v + b.v, a.len + b.len}; }
  static S mp(F f, S x) { return {x.v + f * x.len, x.len}; }
  static F comp(F f, F g) { return f + g; } // f after g
};
template<class M = AddSum>
struct ZKWSegTree {
  using S = typename M::S; using F = typename M::F;
  int n = 0, m = 1, lg = 0;
  V<S> t; V<F> d;
  ZKWSegTree(int n_ = 0, S x = {}) : ZKWSegTree(V<S>(n_, x)) {}
  ZKWSegTree(const V<S> &a) : n(sz(a)) {
    while ((1 << lg) < n) ++lg;
    m = 1 << lg;
    t.assign(2 * m, M::e()); d.assign(m, M::id());
    rep(i, 0, n) t[m + i] = a[i];
    for (int i = m - 1; i >= 1; --i) pull(i);
  }
  void pull(int k) { t[k] = M::op(t[2 * k], t[2 * k + 1]); }
  void apply(int k, const F &f) {
    t[k] = M::mp(f, t[k]);
    if (k < m) d[k] = M::comp(f, d[k]);
  }
  void push(int k) {
    apply(2 * k, d[k]), apply(2 * k + 1, d[k]), d[k] = M::id();
  }
  void pushPath(int l, int r) {
    for (int i = lg; i >= 1; --i) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
  }
  void set(int p, const S &x) {
    p += m;
    for (int i = lg; i >= 1; --i) push(p >> i);
    t[p] = x;
    for (int i = 1; i <= lg; ++i) pull(p >> i);
  }
  S get(int p) {
    p += m;
    for (int i = lg; i >= 1; --i) push(p >> i);
    return t[p];
  }
  void update(int l, int r, const F &f) {
    if (l >= r) return;
    pushPath(l += m, r += m);
    for (int a = l, b = r; a < b; a >>= 1, b >>= 1) {
      if (a & 1) apply(a++, f);
      if (b & 1) apply(--b, f);
    }
    for (int i = 1; i <= lg; ++i) {
      if (((l >> i) << i) != l) pull(l >> i);
      if (((r >> i) << i) != r) pull((r - 1) >> i);
    }
  }
  S query(int l, int r) {
    if (l >= r) return M::e();
    pushPath(l += m, r += m);
    S sml = M::e(), smr = M::e();
    for (; l < r; l >>= 1, r >>= 1) {
      if (l & 1) sml = M::op(sml, t[l++]);
      if (r & 1) smr = M::op(t[--r], smr);
    }
    return M::op(sml, smr);
  }
};
