// Euler-tour RMQ LCA on 0-indexed tree.
// Build O(n log n) time/mem; lca/dist O(1).
// Assumes connected tree; root defaults to 0.
struct LCAO1 {
  int n = 0;
  vi tin, dep;
  RMQ rmq;

  LCAO1(const vvi & adj = {}, int root = 0) {build(adj, root);}

  void build(const vvi & adj, int root = 0) {
    if (!(n = sz(adj)))return;
    tin = dep = vi(n, 0);
    vll tour;
    // Pack (dep[u], u) as ll(dep[u])*n + u.
    auto dfs = [ & ](auto & self, int u, int p)->void {
      tin[u] = sz(tour);
      tour.push_back(ll(dep[u]) * n + u);
      for (int v:adj[u])
        if (v != p) {
          dep[v] = dep[u] + 1;
          self(self, v, u);
          tour.push_back(ll(dep[u]) * n + u);}};
    dfs(dfs, root, root);
    rmq = RMQ(tour);}

  int lca(int u, int v)const {
    int l = tin[u], r = tin[v];
    if (l>r)swap(l, r);
    return int(rmq.qry(l, r + 1) % n);}

  int dist(int u, int v)const {
    return dep[u] + dep[v] - 2 * dep[lca(u, v)];}};
