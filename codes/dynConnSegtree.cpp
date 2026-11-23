// Requires: DSURollback.cpp
struct DynConn {
  int n, q;
  vector<vai2> tr;

  DynConn(int n, int q) : n(n), q(max(1, q)), tr(4 * this->q) {}

  // Edge (u, v) active during time interval [l, r).
  void add_edge(int l, int r, int u, int v) {
    l = max(0, l), r = min(q, r);
    if (l < r) add(1, 0, q, l, r, {u, v});
  }

  template <class F>
  void solve(F&& on_time) {
    RollbackDSU dsu(n);
    dfs(1, 0, q, dsu, on_time);
  }

 private:
  void add(int u, int l, int r, int ql, int qr, const ai2& e) {
    if (ql >= r || qr <= l) return;
    if (ql <= l && r <= qr) {
      tr[u].push_back(e);
      return;
    }
    int m = (l + r) >> 1;
    add(u << 1, l, m, ql, qr, e);
    add(u << 1 | 1, m, r, ql, qr, e);
  }

  template <class F>
  void dfs(int u, int l, int r, RollbackDSU& dsu, F& on_time) {
    int snap = dsu.snapshot();
    for (auto [a, b] : tr[u]) dsu.unite(a, b);
    if (r - l == 1) {
      on_time(l, dsu);
    } else {
      int m = (l + r) >> 1;
      dfs(u << 1, l, m, dsu, on_time);
      dfs(u << 1 | 1, m, r, dsu, on_time);
    }
    dsu.rollback(snap);
  }
};
