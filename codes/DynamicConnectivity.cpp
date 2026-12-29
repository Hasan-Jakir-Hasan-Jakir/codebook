/* Description: Offline dynamic connectivity via segment tree
 * over time and RollbackUF. Supports multiedges, self-loops,
 * add/remove streams, and explicit half-open [l, r) edges
 * (indexed by query order). Requires: UnionFindRollback.
 * Usage: DynConn dc(n); dc.add(u, v); dc.rem(u, v);
 *  dc.addEdge(l, r, u, v); int id = dc.query(u, v); // or ()
 *  vi ans = dc.solve(); // 0/1 for (u,v), #comps for ()
 * Time: O(Q \log Q \log N), Space: O(N + Q \log Q) */
struct DynConn {
  int n, q = 0, comps;
  vi ans;
  V<pii> qs;
  V<array<int, 4>> iv;
  map<pii, pii> act;
  V<V<pii>> seg;
  RollbackUF uf;
  DynConn(int n_ = 0) : n(n_), comps(n_), uf(n_) {}
  void add(int u, int v) {
    if (u > v) swap(u, v);
    auto &[t, c] = act[{u, v}];
    if (!c++) t = q;
  }
  void rem(int u, int v) {
    if (u > v) swap(u, v);
    auto it = act.find({u, v});
    if (it == end(act) || --it->second.second) return;
    if (it->second.first < q)
      iv.push_back({it->second.first, q, u, v});
    act.erase(it);
  }
  void addEdge(int l, int r, int u, int v) {
    if (l < r) iv.push_back({l, r, u, v});
  }
  int query(int u = -1, int v = -1) {
    qs.push_back({u, v});
    return q++;
  }
  void push(int l, int r, pii e) {
    l = max(l, 0), r = min(r, q);
    for (l += q, r += q; l < r; l /= 2, r /= 2) {
      if (l & 1) seg[l++].push_back(e);
      if (r & 1) seg[--r].push_back(e);
    }
  }
  void dfs(int x) {
    int t = uf.time(), pc = comps;
    for (auto [u, v] : seg[x]) comps -= uf.join(u, v);
    if (x < q) dfs(2 * x), dfs(2 * x + 1);
    else {
      auto [u, v] = qs[x - q];
      ans[x - q] = u < 0 ? comps : uf.find(u) == uf.find(v);
    }
    uf.rollback(t), comps = pc;
  }
  vi solve() {
    if (!q) return {};
    seg.assign(2 * q, {}), ans.assign(q, 0);
    for (auto [l, r, u, v] : iv) push(l, r, {u, v});
    for (auto &[e, p] : act) push(p.first, q, e);
    dfs(1);
    return ans;
  }
};
