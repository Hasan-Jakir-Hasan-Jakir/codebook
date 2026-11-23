// Requires: segtreeIter.cpp
template <class T = i64, class Merge = AddOp>
struct HLD {
  int n = 0, timer = 0;
  bool edge_mode = false;
  vi par, dep, heavy, head, pos, sz, order;
  SegTree<T, Merge> seg;

  HLD() = default;
  explicit HLD(const vvi& adj, int root = 0, T id = T{}, Merge merge = Merge{},
               bool edge_mode = false) {
    build(adj, vector<T>(adj.size(), id), root, id, merge, edge_mode);
  }
  HLD(const vvi& adj, const vector<T>& vals, int root = 0, T id = T{},
      Merge merge = Merge{}, bool edge_mode = false) {
    build(adj, vals, root, id, merge, edge_mode);
  }

  void build(const vvi& adj, const vector<T>& vals, int root = 0, T id = T{},
             Merge merge = Merge{}, bool is_edge_mode = false) {
    n = static_cast<int>(adj.size());
    edge_mode = is_edge_mode;
    timer = 0;
    par.assign(n, -1);
    dep.assign(n, 0);
    heavy.assign(n, -1);
    head.assign(n, root);
    pos.assign(n, 0);
    sz.assign(n, 0);
    order.assign(n, 0);
    if (n == 0) {
      seg = SegTree<T, Merge>(0, id, merge);
      return;
    }

    auto dfs1 = [&](auto& self, int u, int p) -> int {
      par[u] = p;
      sz[u] = 1;
      int best = 0;
      for (int v : adj[u]) {
        if (v == p) continue;
        dep[v] = dep[u] + 1;
        int sub = self(self, v, u);
        sz[u] += sub;
        if (sub > best) {
          best = sub;
          heavy[u] = v;
        }
      }
      return sz[u];
    };
    dfs1(dfs1, root, -1);

    auto dfs2 = [&](auto& self, int u, int h) -> void {
      head[u] = h;
      pos[u] = timer;
      order[timer++] = u;
      if (heavy[u] != -1) self(self, heavy[u], h);
      for (int v : adj[u])
        if (v != par[u] && v != heavy[u]) self(self, v, v);
    };
    dfs2(dfs2, root, root);

    vector<T> base(n, id);
    for (int i = 0; i < n; ++i) base[pos[i]] = vals[i];
    if (edge_mode) base[pos[root]] = id;
    seg = SegTree<T, Merge>(base, id, merge);
  }

  void set(int u, const T& val) { seg.set(pos[u], val); }

  void set_edge(int u, int v, const T& val) {
    seg.set(pos[dep[u] > dep[v] ? u : v], val);
  }

  int lca(int u, int v) const {
    while (head[u] != head[v]) {
      if (dep[head[u]] < dep[head[v]]) swap(u, v);
      u = par[head[u]];
    }
    return dep[u] < dep[v] ? u : v;
  }

  template <class F>
  void process_path(int u, int v, F&& f) const {
    while (head[u] != head[v]) {
      if (dep[head[u]] < dep[head[v]]) swap(u, v);
      f(pos[head[u]], pos[u] + 1);
      u = par[head[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    int l = pos[u] + (edge_mode ? 1 : 0), r = pos[v] + 1;
    if (l < r) f(l, r);
  }

  T query_path(int u, int v) const {
    T res = seg.id;
    process_path(u, v, [&](int l, int r) { res = seg.merge(res, seg.query(l, r)); });
    return res;
  }

  T query_subtree(int u) const {
    int l = pos[u] + (edge_mode ? 1 : 0), r = pos[u] + sz[u];
    return l < r ? seg.query(l, r) : seg.id;
  }
};
