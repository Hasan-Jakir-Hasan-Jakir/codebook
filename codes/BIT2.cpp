// 2D Fenwick: point add, closed [r1..r2]x[c1..c2]
// TS:R*C/logRlogC, R*C; req: 0-idx, R, C >= 1
struct BIT2 {
  int r, c; vector<vector<i64>> tree;

  i64 ask(int x, int y) const {
    i64 ans = 0;
    for (; x > 0; x &= x - 1)
      for (int j = y; j > 0; j &= j - 1)
        ans += tree[x][j];
    return ans; }

  // Build 2D Fenwick from 0-idx R x C grid
  // TS:R*C, R*C; req: R, C >= 1
  BIT2(vector<vector<int>> const &grid) {
    r = grid.size() + 1, c = grid[0].size() + 1;
    tree.assign(r, vector<i64>(c, 0));
    for (int i = 1; i < r; ++i)
      for (int j = 1; j < c; ++j) {
        tree[i][j] += grid[i - 1][j - 1];
        int p = j + (j & -j);
        if (p < c) tree[i][p] += tree[i][j]; }
    for (int i = 1; i < r; ++i)
      if (i + (i & -i) < r)
        for (int j = 1; j < c; ++j)
          tree[i + (i & -i)][j] += tree[i][j]; }

  // Point add: g[i][j] += v (0-indexed)
  // TS:logRlogC, 1; req: 0 <= i < R, 0 <= j < C
  void upd(int i, int j, int v) {
    for (++i, ++j; i < r; i += i & -i)
      for (int k = j; k < c; k += k & -k)
        tree[i][k] += v; }

  // Subgrid sum on 0-idx closed [r1..r2] x [c1..c2]
  // TS:logRlogC, 1; req: 0<=r1<=r2<R, 0<=c1<=c2<C
  i64 ask(int r1, int c1, int r2, int c2) const {
    return ask(r2 + 1, c2 + 1) - ask(r2 + 1, c1)
         - ask(r1, c2 + 1) + ask(r1, c1); }};
