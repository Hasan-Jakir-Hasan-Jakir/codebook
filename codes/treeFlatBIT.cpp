// Euler-tour BITs: point/sub/path sum, 0-idx.
// Build O(N log N); ops O(log N); root=0.
// For XOR: swap BIT +/- for ^ in add/sum.
struct TreeBIT {
  int n = 0;
  LCA lca;
  BIT subBit, pathBit;
  vll val;

  TreeBIT() {}

  TreeBIT(const vvi & adj, const vll & init = {},
    int root = 0) {
    build(adj, init, root);}

  void build(const vvi & adj, const vll & init = {},
    int root = 0) {
    n = sz(adj);
    lca.build(adj, root);
    subBit = BIT(n), pathBit = BIT(n + 1);
    val.assign(n, 0);
    for (int u = 0; u<sz(init); ++u)add(u, init[u]);}

  void add(int u, ll delta) {
    val[u] += delta;
    subBit.add(lca.tin[u], delta);
    // +delta at tin, -delta at tout: root->u.
    pathBit.add(lca.tin[u], delta);
    pathBit.add(lca.tout[u], - delta);}

  void setVal(int u, ll x) {add(u, x - val[u]);}

  ll qrySub(int u)const {
    return subBit.sum(lca.tin[u], lca.tout[u]);}

  ll rootSum(int u)const {return pathBit.sum(lca.tin[u] + 1);}
  // Adds LCA back once (cancelled in 2*w).

  ll qryPath(int u, int v)const {
    int w = lca.lca(u, v);
    return rootSum(u) + rootSum(v) - 2 * rootSum(w) +
      val[w];}};
