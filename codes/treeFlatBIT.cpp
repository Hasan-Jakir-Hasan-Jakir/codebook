// Requires: fenwick.cpp, LCALift.cpp
struct TreeFlatSum {
  int n = 0;
  LCA lca;
  BIT sub_bit, path_bit;
  v64 val;

  TreeFlatSum() = default;
  TreeFlatSum(const vvi& adj, const v64& init_val, int root = 0) {
    build(adj, init_val, root);
  }

  void build(const vvi& adj, const v64& init_val, int root = 0) {
    n = static_cast<int>(adj.size());
    lca.build(adj, root);
    sub_bit = BIT(n);
    path_bit = BIT(n + 1);
    val.assign(n, 0);
    for (int u = 0; u < n; ++u) add(u, init_val[u]);
  }

  void add(int u, i64 delta) {
    val[u] += delta;
    sub_bit.add(lca.tin[u], delta);
    path_bit.add(lca.tin[u], delta);
    path_bit.add(lca.tout[u], -delta);
  }

  void set(int u, i64 x) { add(u, x - val[u]); }

  i64 query_subtree(int u) const {
    return sub_bit.sum(lca.tin[u], lca.tout[u]);
  }

  i64 root_sum(int u) const { return path_bit.sum(lca.tin[u] + 1); }

  i64 query_path(int u, int v) const {
    int w = lca.lca(u, v);
    return root_sum(u) + root_sum(v) - 2 * root_sum(w) + val[w];
  }
};

struct TreeFlatXor {
  int n = 0;
  LCA lca;
  v64 tx_sub, tx_path, val;

  TreeFlatXor() = default;
  TreeFlatXor(const vvi& adj, const v64& init_val, int root = 0) {
    build(adj, init_val, root);
  }

  void build(const vvi& adj, const v64& init_val, int root = 0) {
    n = static_cast<int>(adj.size());
    lca.build(adj, root);
    tx_sub.assign(n + 1, 0);
    tx_path.assign(n + 2, 0);
    val.assign(n, 0);
    for (int u = 0; u < n; ++u) xor_add(u, init_val[u]);
  }

  void xor_add(int u, i64 delta) {
    val[u] ^= delta;
    for (int i = lca.tin[u] + 1; i <= n; i += i & -i) tx_sub[i] ^= delta;
    for (int i = lca.tin[u] + 1; i <= n + 1; i += i & -i) tx_path[i] ^= delta;
    for (int i = lca.tout[u] + 1; i <= n + 1; i += i & -i) tx_path[i] ^= delta;
  }

  void set(int u, i64 x) { xor_add(u, x ^ val[u]); }

  i64 query_subtree(int u) const {
    i64 res = 0;
    for (int i = lca.tout[u]; i > 0; i -= i & -i) res ^= tx_sub[i];
    for (int i = lca.tin[u]; i > 0; i -= i & -i) res ^= tx_sub[i];
    return res;
  }

  i64 root_xor(int u) const {
    i64 res = 0;
    for (int i = lca.tin[u] + 1; i > 0; i -= i & -i) res ^= tx_path[i];
    return res;
  }

  i64 query_path(int u, int v) const {
    return root_xor(u) ^ root_xor(v) ^ val[lca.lca(u, v)];
  }
};
