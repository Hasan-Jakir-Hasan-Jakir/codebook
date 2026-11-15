// SegTree (Euler): point assign, range sum [l, r)
// TS:N/logN, N; req: 0-idx, N >= 1, 0 <= l <= r <= N
struct Seg {
  int n; vector<i64> tree;

  void build(int i, int l, int r, auto const &v) {
    if (l + 1 == r) {
      tree[i] = v[l];
      return; }
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    build(i + 1, l, m, v);
    build(rc, m, r, v);
    tree[i] = tree[i + 1] + tree[rc]; }

  void upd(int i, int l, int r, int j, int v) {
    if (l + 1 == r) {
      tree[i] = v;
      return; }
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    if (j < m) upd(i + 1, l, m, j, v);
    else upd(rc, m, r, j, v);
    tree[i] = tree[i + 1] + tree[rc]; }

  i64 ask(int i, int l, int r, int lo, int hi) const {
    if (hi <= l || r <= lo) return 0;
    if (lo <= l && r <= hi) return tree[i];
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    return ask(i + 1, l, m, lo, hi)
         + ask(rc, m, r, lo, hi); }

  // Build Euler-layout segtree from v[0..N)
  // TS:N, N; req: N >= 1
  Seg(vector<int> const &v) {
    tree.resize(2 * (n = size(v)) - 1);
    build(0, 0, n, v); }

  // Point assign: a[j] = v (0-indexed)
  // TS:logN, logN; req: 0 <= j < N
  void upd(int j, int v) { upd(0, 0, n, j, v); }

  // Range sum on half-open 0-idx [l, r)
  // TS:logN, logN; req: 0 <= l <= r <= N
  i64 ask(int l, int r) const {
    return ask(0, 0, n, l, r); }};
