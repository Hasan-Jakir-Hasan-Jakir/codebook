// Kruskal MST & Reconstruction Tree (0-idx).
// Edges {u, v, wt}; allows disconnected.
// kruskal: O(E log E), returns {wt, edgeIdx}.

pair<ll,
  vi>kruskal(int n, const vector<tuple<int, int,
  ll>> & edges) {
  int m = sz(edges);
  vi ord(m), res;
  iota(all(ord), 0);
  sort(all(ord), [ & ](int i,
    int j){return get<2>(edges[i])<get<2>(edges[j]);});
  DSU dsu(n);
  ll totWt = 0;
  for (int i:ord) {
    auto[u, v, wt] = edges[i];
    if (dsu.unite(u, v))totWt += wt, res.push_back(i);}
  return{totWt, res};}
// Leaves 0..n-1 (-INF); val non-decreasing up.
// Subtree u spans leaves[tin[u], tout[u]).
// Build O(E log E + V log V); lift O(log V).
struct KRT {
  int n = 0, nodeCnt = 0, lg = 0;
  vll val;
  vvi adj, up;
  vi roots, tin, tout, leaves;

  KRT() {}

  KRT(int numV, const vector<tuple<int, int,
    ll>> & edges = {}) {
    build(numV, edges);}

  void build(int numV, const vector<tuple<int, int,
    ll>> & edges) {
    n = nodeCnt = numV;
    val.assign(n, - INF), adj.assign(n, {});
    int m = sz(edges);
    vi ord(m), compRt(n);
    iota(all(ord), 0), iota(all(compRt), 0);
    sort(all(ord), [ & ](int i,
      int j){return get<2>(edges[i])<get<2>(edges[j]);});
    DSU dsu(n);
    for (int i:ord) {
      auto[u, v, wt] = edges[i];
      int a = dsu.find(u), b = dsu.find(v);
      if (a == b)continue;
      int node = nodeCnt++;
      val.push_back(wt);
      adj.push_back({compRt[a], compRt[b]});
      dsu.unite(a, b);
      compRt[dsu.find(a)] = node;}
    lg = 32 - __builtin_clz(max(1, nodeCnt));
    up.assign(lg, vi(nodeCnt, 0));
    tin = tout = vi(nodeCnt, 0);
    leaves.clear(), roots.clear();
    auto dfs = [ & ](auto & self, int u, int par)->void {
      up[0][u] = par, tin[u] = sz(leaves);
      if (u<n)leaves.push_back(u);
      for (int ch:adj[u])self(self, ch, u);
      tout[u] = sz(leaves);};
    for (int i = 0; i<n; ++i)
      if (dsu.find(i) == i)
        roots.push_back(compRt[i]),
          dfs(dfs, compRt[i], compRt[i]);
    for (int k = 1; k<lg; ++k)
      for (int u = 0; u<nodeCnt; ++u)
        up[k][u] = up[k - 1][up[k - 1][u]];}
  // Highest anc of u with val <= lim.

  int lift(int u, ll lim)const {
    for (int k = lg - 1; k >= 0; --k)
      if (val[up[k][u]] <= lim)u = up[k][u];
    return u;}};
