struct LCA {
  int n = 0, lg = 0, timer = 0;
  vi tin, tout, dep;
  vvi up;

  LCA() = default;
  explicit LCA(const vvi& adj, int root = 0) { build(adj, root); }

  void build(const vvi& adj, int root = 0) {
    n = static_cast<int>(adj.size());
    if (n == 0) return;
    lg = 32 - __builtin_clz(n);
    timer = 0;
    tin.assign(n, 0);
    tout.assign(n, 0);
    dep.assign(n, 0);
    up.assign(lg, vi(n, root));
    auto dfs = [&](auto& self, int u, int p) -> void {
      tin[u] = timer++;
      up[0][u] = p;
      for (int v : adj[u]) {
        if (v != p) {
          dep[v] = dep[u] + 1;
          self(self, v, u);
        }
      }
      tout[u] = timer;
    };
    dfs(dfs, root, root);
    for (int k = 1; k < lg; ++k)
      for (int u = 0; u < n; ++u) up[k][u] = up[k - 1][up[k - 1][u]];
  }

  bool is_anc(int u, int v) const {
    return tin[u] <= tin[v] && tout[v] <= tout[u];
  }

  int lca(int u, int v) const {
    if (is_anc(u, v)) return u;
    if (is_anc(v, u)) return v;
    for (int k = lg - 1; k >= 0; --k)
      if (!is_anc(up[k][u], v)) u = up[k][u];
    return up[0][u];
  }

  int lca(int u, int v, int r) const { return lca(u, v) ^ lca(u, r) ^ lca(v, r); }

  int kth_anc(int u, int k) const {
    if (k < 0 || k > dep[u]) return -1;
    for (int b = 0; k > 0; ++b, k >>= 1)
      if (k & 1) u = up[b][u];
    return u;
  }

  int dist(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }

  // k-th vertex on path from u to v (0 -> u, dist -> v), or -1 if out of range.
  int jump(int u, int v, int k) const {
    int w = lca(u, v);
    int d1 = dep[u] - dep[w], d = d1 + dep[v] - dep[w];
    if (k < 0 || k > d) return -1;
    return k <= d1 ? kth_anc(u, k) : kth_anc(v, d - k);
  }
};
