/* Description: Disjoint Sparse Table for static associative
 * (not necessarily commutative or idempotent) range queries
 * over [l, r). Does not require an identity element.
 * Usage:
 *  DisjointSparseTable dst(a, [](ll x, ll y) {
 *    return x * y % MOD;
 *  }); // default op is plus<T>
 *  dst.query(l, r); // 0 <= l < r <= sz(a)
 * Time: O(N \log N) build, O(1) query. Space: O(N \log N). */
template<class T, class F = plus<T>>
struct DisjointSparseTable {
  int n;
  F op;
  V<V<T>> st;
  DisjointSparseTable(const V<T> &a = {}, F f = {})
      : n(sz(a)), op(std::move(f)) {
    if (!n) return;
    st.reserve(n > 1 ? 32 - __builtin_clz(n - 1) : 1);
    st.push_back(a);
    for (int h = 2; h < n; h *= 2) {
      auto &t = st.emplace_back(a);
      for (int m = h; m < n; m += h * 2) {
        for (int i = m - 1; i > m - h; --i)
          t[i - 1] = op(a[i - 1], t[i]);
        rep(i, m + 1, min(n, m + h))
          t[i] = op(t[i - 1], a[i]);
      }
    }
  }
  T query(int l, int r) const {
    if (l == --r) return st[0][l];
    int k = 31 - __builtin_clz(l ^ r);
    return op(st[k][l], st[k][r]);
  }
};
