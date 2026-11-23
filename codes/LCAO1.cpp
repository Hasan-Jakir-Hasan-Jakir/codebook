// Requires: sparseTable.cpp
struct LCA_O1 {
  int n = 0;
  vi first, dep;
  SparseTable<ai2> st;

  LCA_O1() = default;
  explicit LCA_O1(const vvi& adj, int root = 0) { build(adj, root); }

  void build(const vvi& adj, int root = 0) {
    n = static_cast<int>(adj.size());
    if (n == 0) return;
    first.assign(n, 0);
    dep.assign(n, 0);
    vai2 tour;
    tour.reserve(2 * n - 1);
    auto dfs = [&](auto& self, int u, int p) -> void {
      first[u] = static_cast<int>(tour.size());
      tour.push_back({dep[u], u});
      for (int v : adj[u]) {
        if (v != p) {
          dep[v] = dep[u] + 1;
          self(self, v, u);
          tour.push_back({dep[u], u});
        }
      }
    };
    dfs(dfs, root, root);
    st.init(tour);
  }

  int lca(int u, int v) const {
    int l = first[u], r = first[v];
    if (l > r) swap(l, r);
    return st.query(l, r + 1)[1];
  }

  int dist(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
};
