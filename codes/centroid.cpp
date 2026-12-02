// Centroid decomp on 0-indexed nonempty tree.
// Build O(n log n) time, O(n) space.
struct Centroid {
  int n = 0, root = - 1;
  // par: centroid parent (-1 at root).
  vi par, dep, sub, dead;
  vvi cenTree;

  Centroid(const vvi & adj = {}) {
    if (sz(adj))build(adj);}

  int dfsSz(const vvi & adj, int u, int p) {
    sub[u] = 1;
    for (int v:adj[u])
      if (v != p && !dead[v])sub[u] += dfsSz(adj, v, u);
    return sub[u];}

  int findCen(const vvi & adj, int u, int p, int t) {
    for (int v:adj[u])
      if (v != p && !dead[v] && sub[v] * 2>t)
        return findCen(adj, v, u, t);
    return u;}

  void build(const vvi & adj, int u, int p, int d) {
    int tot = dfsSz(adj, u, - 1);
    int c = findCen(adj, u, - 1, tot);
    dead[c] = 1, par[c] = p, dep[c] = d;
    if (p == - 1)root = c;else cenTree[p].push_back(c);
    for (int v:adj[c])if (!dead[v])build(adj, v, c, d + 1);}

  void build(const vvi & adj) {
    n = sz(adj), root = - 1;
    par.assign(n, - 1);
    dep = sub = dead = vi(n, 0);
    cenTree.assign(n, {});
    if (n)build(adj, 0, - 1, 0);}};
