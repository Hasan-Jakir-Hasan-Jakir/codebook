struct BIT {
  int n; vector<i64> tree;

  BIT(vector<int> const &v) {
    tree.assign(n = v.size() + 1, 0);
    for (int i = 1; i < n; ++i) {
      tree[i] += v[i - 1];
      int p = i + (i & -i);
      if (p < n) tree[p] += tree[i]; }}

  void upd(int i, int v) { // 0-based
    for (++i; i < n; i += i & -i) tree[i] += v; }

  i64 ask(int i) const { // prefix [0, i)
    return i == 0 ? 0 : tree[i] + ask(i & i - 1); }
  i64 ask(int lo, int hi) const { // [lo, hi)
    return ask(hi) - ask(lo); }};

struct BIT2 {
  int r, c; vector<vector<i64>> tree;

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

  void upd(int i, int j, int v) { // 0-based
    for (++i, ++j; i < r; i += i & -i)
      for (int k = j; k < c; k += k & -k)
        tree[i][k] += v; }

  i64 ask(int x, int y) const { // 1-based prefix
    i64 ans = 0;
    for (; x > 0; x &= x - 1)
      for (int j = y; j > 0; j &= j - 1)
        ans += tree[x][j];
    return ans; }

  i64 ask(int r1, int c1, int r2, int c2) const {
    return ask(r2 + 1, c2 + 1) - ask(r2 + 1, c1)
         - ask(r1, c2 + 1) + ask(r1, c1); }};

struct DST {
  int R, C; vector<vector<i64>> table;

  DST(vector<int> const &v) { // size(v) >= 1
    C = v.size();
    R = C > 1 ? 32 - __builtin_clz(C - 1) : 1;
    table.assign(R, vector<i64>(all(v)));
    for (int i = 1; i < R; ++i) {
      int len = 1 << i;
      auto &t = table[i];
      for (int lo = 0; lo < C; lo += 2 * len) {
        int mid = min(C - 2, lo + len - 2);
        for (int j = mid; j >= lo; --j)
          t[j] = min(t[j], t[j + 1]);
        int hi = min(C, lo + 2 * len);
        for (int j = lo + len + 1; j < hi; ++j)
          t[j] = min(t[j], t[j - 1]); }}}

  i64 ask(int lo, int hi) const { // 0-based [lo, hi)
    if (lo == --hi) return table[0][lo];
    int r = 31 - __builtin_clz(lo ^ hi);
    return min(table[r][lo], table[r][hi]); }};

struct Lazy {
  int n; vector<array<i64, 2>> tree;

  Lazy(vector<int> const &v) { // v non-empty
    tree.assign(2 * (n = size(v)) - 1, {0, 0});
    build(0, 0, n, v); }

  void build(int i, int l, int r, auto const &v) {
    if (l + 1 == r) {
      tree[i] = {v[l], 0};
      return; }
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    build(i + 1, l, m, v);
    build(rc, m, r, v);
    tree[i][0] = tree[i + 1][0] + tree[rc][0]; }

  void push(int i, int l, int r) {
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    i64 d = tree[i][1];
    tree[i][1] = 0;
    tree[i + 1][0] += (m - l) * d;
    tree[i + 1][1] += d;
    tree[rc][0] += (r - m) * d;
    tree[rc][1] += d; }

  void upd(int i, int l, int r,
           int lo, int hi, int v) {
    if (hi <= l || r <= lo) return;
    if (lo <= l && r <= hi) {
      tree[i][0] += i64(r - l) * v;
      tree[i][1] += v;
      return; }
    if (tree[i][1]) push(i, l, r);
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    upd(i + 1, l, m, lo, hi, v);
    upd(rc, m, r, lo, hi, v);
    tree[i][0] = tree[i + 1][0] + tree[rc][0]; }

  i64 ask(int i, int l, int r, int lo, int hi) {
    if (hi <= l || r <= lo) return 0;
    if (lo <= l && r <= hi) return tree[i][0];
    if (tree[i][1]) push(i, l, r);
    int m = (l + r) >> 1, rc = i + ((r - l) & ~1);
    return ask(i + 1, l, m, lo, hi)
         + ask(rc, m, r, lo, hi); }

  void upd(int l, int r, int v) {
    upd(0, 0, n, l, r, v); }
  i64 ask(int l, int r) {
    return ask(0, 0, n, l, r); }};

struct Seg {
  int n; vector<i64> tree;

  Seg(vector<int> const &v) {
    tree.resize(2 * (n = size(v)) - 1);
    build(0, 0, n, v); }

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

  void upd(int j, int v) { upd(0, 0, n, j, v); }
  i64 ask(int l, int r) const {
    return ask(0, 0, n, l, r); }};

struct Seg2 {
  int R, C; vector<vector<i64>> tree;

  Seg2(vector<string> const &g) {
    R = g.size(), C = g[0].size();
    tree.assign(2 * R - 1, vector<i64>(2 * C - 1, 0));
    build2(0, 0, R, g); }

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

  void upd(int x, int y) { upd2(0, 0, R, x, y); }
  i64 ask(int r1, int c1, int r2, int c2) const {
    return ask2(0, 0, R, r1, c1, r2, c2); }};
