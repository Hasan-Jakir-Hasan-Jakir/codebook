// Requires: DSU.cpp
// Edges: {u, v, w}. Returns {mst_weight, chosen_edge_indices}.
inline pair<i64, vi> kruskal_mst(int n, const vai3& edges) {
  int m = static_cast<int>(edges.size());
  vi ord(m);
  iota(all(ord), 0);
  sort(all(ord), [&](int i, int j) { return edges[i][2] < edges[j][2]; });
  DSU dsu(n);
  i64 total = 0;
  vi chosen;
  for (int idx : ord) {
    auto [u, v, w] = edges[idx];
    if (dsu.unite(u, v)) {
      total += w;
      chosen.push_back(idx);
    }
  }
  return {total, chosen};
}

struct KruskalRT {
  int n = 0, tot = 0, lg = 0;
  v64 val;
  vvi adj, up;
  vi roots, sub_l, sub_r, leaf_ord;

  KruskalRT() = default;
  KruskalRT(int n, const vai3& edges) { build(n, edges); }

  void build(int n_verts, const vai3& edges) {
    n = n_verts;
    tot = n;
    val.assign(n, -INF);
    adj.assign(n, {});
    int m = static_cast<int>(edges.size());
    vi ord(m);
    iota(all(ord), 0);
    sort(all(ord), [&](int i, int j) { return edges[i][2] < edges[j][2]; });

    DSU dsu(n);
    vi comp_node(n);
    iota(all(comp_node), 0);
    for (int idx : ord) {
      auto [u, v, w] = edges[idx];
      int a = dsu.find(u), b = dsu.find(v);
      if (a == b) continue;
      int nw = tot++;
      val.push_back(w);
      adj.push_back({comp_node[a], comp_node[b]});
      dsu.unite(a, b);
      comp_node[dsu.find(a)] = nw;
    }

    lg = 1;
    while ((1 << lg) <= max(1, tot)) ++lg;
    up.assign(lg, vi(tot, 0));
    sub_l.assign(tot, 0);
    sub_r.assign(tot, 0);
    leaf_ord.clear();
    roots.clear();

    vector<bool> is_root(tot, true);
    for (int u = 0; u < tot; ++u)
      for (int c : adj[u]) is_root[c] = false;

    auto dfs = [&](auto& self, int u, int p) -> void {
      up[0][u] = p;
      sub_l[u] = static_cast<int>(leaf_ord.size());
      if (u < n) leaf_ord.push_back(u);
      for (int c : adj[u]) self(self, c, u);
      sub_r[u] = static_cast<int>(leaf_ord.size());
    };
    for (int u = 0; u < tot; ++u) {
      if (is_root[u]) {
        roots.push_back(u);
        dfs(dfs, u, u);
      }
    }
    for (int k = 1; k < lg; ++k)
      for (int u = 0; u < tot; ++u) up[k][u] = up[k - 1][up[k - 1][u]];
  }

  // Highest ancestor of u whose internal edge weight <= limit.
  int lift(int u, i64 limit) const {
    for (int k = lg - 1; k >= 0; --k)
      if (val[up[k][u]] <= limit) u = up[k][u];
    return u;
  }
};
