struct DsuOnTree {
  int n = 0, root = 0, timer = 0;
  vvi g;
  vi sz, heavy, tin, tout, order;

  DsuOnTree() = default;
  explicit DsuOnTree(const vvi& adj, int root = 0) { build(adj, root); }

  void build(const vvi& adj, int r = 0) {
    n = static_cast<int>(adj.size());
    root = r;
    g = adj;
    timer = 0;
    sz.assign(n, 0);
    heavy.assign(n, -1);
    tin.assign(n, 0);
    tout.assign(n, 0);
    order.assign(n, 0);
    if (n == 0) return;
    auto dfs = [&](auto& self, int u, int p) -> void {
      tin[u] = timer;
      order[timer++] = u;
      sz[u] = 1;
      int best = 0;
      for (int v : g[u]) {
        if (v == p) continue;
        self(self, v, u);
        sz[u] += sz[v];
        if (sz[v] > best) {
          best = sz[v];
          heavy[u] = v;
        }
      }
      tout[u] = timer;
    };
    dfs(dfs, root, -1);
  }

  template <class Add, class Rem, class Ans>
  void run(Add&& add, Rem&& rem, Ans&& ans) const {
    if (n == 0) return;
    auto dfs = [&](auto& self, int u, int p, bool keep) -> void {
      for (int v : g[u])
        if (v != p && v != heavy[u]) self(self, v, u, false);
      if (heavy[u] != -1) self(self, heavy[u], u, true);
      for (int v : g[u]) {
        if (v != p && v != heavy[u]) {
          for (int i = tin[v]; i < tout[v]; ++i) add(order[i]);
        }
      }
      add(u);
      ans(u);
      if (!keep) {
        for (int i = tin[u]; i < tout[u]; ++i) rem(order[i]);
      }
    };
    dfs(dfs, root, -1, false);
  }
};
