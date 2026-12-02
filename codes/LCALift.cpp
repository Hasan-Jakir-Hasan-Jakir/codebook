// Binary lifting LCA on 0-indexed tree.
// Build O(N log N) time/mem; queries O(log N).
// Assumes connected tree; root defaults to 0.
struct LCA {
  int n = 0, lg = 0;
  vi tin, tout, dep;
  vvi up;

  LCA() {}

  LCA(const vvi & adj, int root = 0) {build(adj, root);}

  void build(const vvi & adj, int root = 0) {
    n = sz(adj), lg = 32 - __builtin_clz(n);
    tin = tout = dep = vi(n, 0);
    up.assign(lg, vi(n, root));
    int timer = 0;
    auto dfs = [ & ](auto & self, int u, int p)->void {
      tin[u] = timer++, up[0][u] = p;
      for (int v:adj[u])
        if (v != p)dep[v] = dep[u] + 1, self(self, v, u);
      tout[u] = timer;};
    dfs(dfs, root, root);
    for (int k = 1; k<lg; ++k)
      for (int u = 0; u<n; ++u)
        up[k][u] = up[k - 1][up[k - 1][u]];}

  bool isAnc(int u, int v)const {
    return tin[u] <= tin[v] && tout[v] <= tout[u];}

  int lca(int u, int v)const {
    if (isAnc(u, v))return u;
    if (isAnc(v, u))return v;
    for (int k = lg - 1; k >= 0; --k)
      if (!isAnc(up[k][u], v))u = up[k][u];
    return up[0][u];}
  // LCA of u and v when tree is rooted at r.

  int lca(int u, int v, int root)const {
    return lca(u, v) ^ lca(u, root) ^ lca(v, root);}
  // k-th ancestor of u (0->u), -1 if none.

  int kth(int u, int k)const {
    if (k<0 || k>dep[u])return - 1;
    for (int b = 0; k; ++b, k >>= 1)if (k & 1)u = up[b][u];
    return u;}

  int dist(int u, int v)const {
    return dep[u] + dep[v] - 2 * dep[lca(u, v)];}
  // k-th node on u->v (0->u), -1 if OOB.

  int jump(int u, int v, int k)const {
    int w = lca(u, v), up1 = dep[u] - dep[w];
    int len = up1 + dep[v] - dep[w];
    if (k<0 || k>len)return - 1;
    return k <= up1?kth(u, k):kth(v, len - k);}};
