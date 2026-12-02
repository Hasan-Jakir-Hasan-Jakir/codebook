// Offline dynamic connectivity on [0, q).
// 0-indexed u, v; edges active on [l, r).
// Time: O((n + q + E log q) log n).
struct DynConn {
  int n, q;
  vvpii tree;

  DynConn(int n, int q):n(n), q(q), tree(4 * q) {}

  void upd(int node, int l, int r, int ql, int qr, pii e) {
    if (ql >= r || qr <= l)return;
    if (ql <= l && r <= qr) {
      tree[node].push_back(e);
      return;}
    int mid = (l + r) / 2;
    upd(2 * node, l, mid, ql, qr, e);
    upd(2 * node + 1, mid, r, ql, qr, e);}

  void add(int l, int r, int u, int v) {
    if (l<r)upd(1, 0, q, l, r, {u, v});}

  void dfs(int node, int l, int r, RollbackDSU & dsu,
    vi & ans) {
    int snapSz = dsu.snap();
    for (auto[a, b]:tree[node])dsu.unite(a, b);
    if (r - l == 1) {
      // Answer custom queries at time l here.
      ans[l] = dsu.comps;
    }else {
      int mid = (l + r) / 2;
      dfs(2 * node, l, mid, dsu, ans);
      dfs(2 * node + 1, mid, r, dsu, ans);}
    dsu.rollback(snapSz);}

  vi solve() {
    vi ans(q);
    if (!q)return ans;
    RollbackDSU dsu(n);
    dfs(1, 0, q, dsu, ans);
    return ans;}};
