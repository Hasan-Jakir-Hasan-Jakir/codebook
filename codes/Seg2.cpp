// 2D SegTree: flip '*' cell, sum [r1, r2) x [c1, c2)
// TS:R*C/logRlogC, R*C; req: 0-idx, R, C >= 1
struct Seg2 {
  int R, C; vector<vector<i64>> tree;

  void build2(int i, int l, int r, auto const &g) {
    if (l + 1 == r) return build(i, 0, 0, C, l, g);
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    build2(i + 1, l, m, g);
    build2(rc, m, r, g);
    for (int j = 0; j < 2 * C - 1; ++j)
      tree[i][j] = tree[i + 1][j] + tree[rc][j]; }

  void build(int t, int i, int l, int r, int j,
             auto const &g) {
    if (l + 1 == r) {
      tree[t][i] = g[j][l] == '*';
      return; }
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    build(t, i + 1, l, m, j, g);
    build(t, rc, m, r, j, g);
    tree[t][i] = tree[t][i + 1] + tree[t][rc]; }

  void pull2(int t, int tl, int tr,
             int i, int l, int r, int j) {
    tree[t][i] = tree[tl][i] + tree[tr][i];
    if (l + 1 == r) return;
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    if (j < m) pull2(t, tl, tr, i + 1, l, m, j);
    else pull2(t, tl, tr, rc, m, r, j); }

  void upd2(int i, int l, int r, int x, int y) {
    if (l + 1 == r) return upd(i, 0, 0, C, y);
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    if (x < m) upd2(i + 1, l, m, x, y);
    else upd2(rc, m, r, x, y);
    pull2(i, i + 1, rc, 0, 0, C, y); }

  void upd(int t, int i, int l, int r, int y) {
    if (l + 1 == r) {
      tree[t][i] ^= 1;
      return; }
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    if (y < m) upd(t, i + 1, l, m, y);
    else upd(t, rc, m, r, y);
    tree[t][i] = tree[t][i + 1] + tree[t][rc]; }

  i64 ask2(int i, int l, int r,
           int r1, int c1, int r2, int c2) const {
    if (r2 <= l || r <= r1) return 0;
    if (r1 <= l && r <= r2)
      return ask(i, 0, 0, C, c1, c2);
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    return ask2(i + 1, l, m, r1, c1, r2, c2)
         + ask2(rc, m, r, r1, c1, r2, c2); }

  i64 ask(int t, int i, int l, int r,
          int lo, int hi) const {
    if (hi <= l || r <= lo) return 0;
    if (lo <= l && r <= hi) return tree[t][i];
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    return ask(t, i + 1, l, m, lo, hi)
         + ask(t, rc, m, r, lo, hi); }

  // Build 2D segtree counting '*' cells in g
  // TS:R*C, R*C; req: R, C >= 1, rectangular grid
  Seg2(vector<string> const &g) {
    R = g.size(), C = g[0].size();
    tree.assign(2 * R - 1, vector<i64>(2 * C - 1, 0));
    build2(0, 0, R, g); }

  // Flip cell (x, y) between '*' and '.' (0-idx)
  // TS:logRlogC, logR+logC; req: 0<=x<R, 0<=y<C
  void upd(int x, int y) { upd2(0, 0, R, x, y); }

  // Count '*' in [r1, r2) x [c1, c2) (0<=r1, c1)
  // TS:logRlogC, logR+logC; req: r1<=r2<=R, c1<=c2<=C
  i64 ask(int r1, int c1, int r2, int c2) const {
    return ask2(0, 0, R, r1, c1, r2, c2); }};
