// 1D Fenwick: point add, range sum on 0-idx [lo, hi)
// TS:N/logN, N; req: 0 <= lo <= hi <= N, N >= 0
struct BIT {
  int n; vector<i64> tree;

  i64 ask(int i) const {
    i64 ans = 0;
    for (; i > 0; i &= i - 1) ans += tree[i];
    return ans; }

  // Build Fenwick tree from v[0..N)
  // TS:N, N; req: N >= 0
  BIT(vector<int> const &v) {
    tree.assign(n = v.size() + 1, 0);
    for (int i = 1; i < n; ++i) {
      tree[i] += v[i - 1];
      int p = i + (i & -i);
      if (p < n) tree[p] += tree[i]; }}

  // Point add: a[i] += v (0-indexed)
  // TS:logN, 1; req: 0 <= i < N
  void upd(int i, int v) {
    for (++i; i < n; i += i & -i) tree[i] += v; }

  // Range sum on half-open 0-idx [lo, hi)
  // TS:logN, 1; req: 0 <= lo <= hi <= N
  i64 ask(int lo, int hi) const {
    return ask(hi) - ask(lo); }};
