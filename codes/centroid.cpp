struct CentroidDecomp {
  int n = 0, root = -1;
  vi par, lvl, sz;
  vvi ctree;  // directed parent -> child centroid tree

  CentroidDecomp() = default;
  explicit CentroidDecomp(const vvi& adj) { build(adj); }

  void build(const vvi& adj) {
    n = static_cast<int>(adj.size());
    par.assign(n, -1);
    lvl.assign(n, 0);
    sz.assign(n, 0);
    ctree.assign(n, {});
    root = -1;
    if (n == 0) return;

    vector<bool> dead(n, false);
    auto calc_sz = [&](auto& self, int u, int p) -> int {
      sz[u] = 1;
      for (int v : adj[u])
        if (v != p && !dead[v]) sz[u] += self(self, v, u);
      return sz[u];
    };
    auto find_cen = [&](auto& self, int u, int p, int tot) -> int {
      for (int v : adj[u])
        if (v != p && !dead[v] && sz[v] * 2 > tot)
          return self(self, v, u, tot);
      return u;
    };
    auto decomp = [&](auto& self, int u, int p, int d) -> void {
      int tot = calc_sz(calc_sz, u, -1);
      int c = find_cen(find_cen, u, -1, tot);
      dead[c] = true;
      par[c] = p;
      lvl[c] = d;
      if (p == -1) root = c;
      else ctree[p].push_back(c);
      for (int v : adj[c])
        if (!dead[v]) self(self, v, c, d + 1);
    };
    decomp(decomp, 0, -1, 0);
  }

  template <class F>
  static void decompose(const vvi& adj, F&& solve_comp) {
    int m = static_cast<int>(adj.size());
    if (m == 0) return;
    vi sub(m, 0);
    vector<bool> dead(m, false);
    auto calc_sz = [&](auto& self, int u, int p) -> int {
      sub[u] = 1;
      for (int v : adj[u])
        if (v != p && !dead[v]) sub[u] += self(self, v, u);
      return sub[u];
    };
    auto find_cen = [&](auto& self, int u, int p, int tot) -> int {
      for (int v : adj[u])
        if (v != p && !dead[v] && sub[v] * 2 > tot)
          return self(self, v, u, tot);
      return u;
    };
    auto go = [&](auto& self, int u) -> void {
      int tot = calc_sz(calc_sz, u, -1);
      int c = find_cen(find_cen, u, -1, tot);
      solve_comp(c, static_cast<const vector<bool>&>(dead));
      dead[c] = true;
      for (int v : adj[c])
        if (!dead[v]) self(self, v);
    };
    go(go, 0);
  }
};
