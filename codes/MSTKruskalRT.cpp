/* Description: Kruskal MST/MSF & Kruskal Reconstruction Tree (0-idx
 * undirected). Leaves 0..n-1 are nodes (val=LLONG_MIN); internal
 * nodes n..tot-1 are MST edges (val=w, non-decreasing toward roots).
 * Min-max-edge u-v path (u!=v) is val[lca(u,v)]. [tin[x],tout[x]) is
 * leaf-only Euler range of x's subtree. Connected iff sz(mst)==max(0,n-1).
 * Assumes MST weight fits in ll. Requires UnionFind.
 * Usage: auto [cost, idx] = kruskal(n, edges); KruskalRT krt(n, edges);
 *  krt.bottleneck(u, v); // LLONG_MIN u==v, LLONG_MAX disc (check lca==-1)
 *  krt.reach(u, lim);    // highest ancestor with val <= lim
 * Time: Build O(M log M + N log N), query O(log N). Space: O(N log N + M). */
struct Edge { int u, v; ll w; };
pair<ll, vi> kruskal(int n, const V<Edge> &e) {
  vi ord(sz(e)), mst;
  iota(all(ord), 0);
  sort(all(ord), [&](int a, int b) { return e[a].w < e[b].w; });
  UF uf(n);
  ll cost = 0;
  for (int i : ord)
    if (uf.join(e[i].u, e[i].v)) cost += e[i].w, mst.push_back(i);
  return {cost, mst};
}
struct KruskalRT {
  int n = 0, tot = 0, lg = 1;
  ll cost = 0;
  vi mst, lc, rc, dep, tin, tout;
  V<ll> val;
  V<vi> up;
  KruskalRT() = default;
  KruskalRT(int _n, const V<Edge> &e) : n(_n) {
    tie(cost, mst) = kruskal(n, e);
    tot = n + sz(mst);
    UF uf(n);
    vi rt(n), par(tot);
    iota(all(rt), 0), iota(all(par), 0);
    val.assign(tot, LLONG_MIN), lc.assign(tot, -1), rc = lc;
    int id = n;
    for (int i : mst) {
      int a = uf.find(e[i].u), b = uf.find(e[i].v);
      uf.join(a, b);
      lc[id] = rt[a], rc[id] = rt[b], val[id] = e[i].w;
      par[lc[id]] = par[rc[id]] = id;
      rt[uf.find(a)] = id++;
    }
    dep.assign(tot, 0), tin.assign(tot, 0), tout.assign(tot, 0);
    for (int i = tot; i--; ) if (par[i] != i) dep[i] = dep[par[i]] + 1;
    while ((1 << lg) <= tot) lg++;
    up.assign(lg, par);
    rep(k, 1, lg) rep(i, 0, tot) up[k][i] = up[k - 1][up[k - 1][i]];
    int t = 0;
    for (int r = tot; r--; ) if (par[r] == r)
      for (vi st = {r}; !st.empty(); ) {
        int v = st.back(); st.pop_back();
        if (v < 0) tout[~v] = t;
        else if (tin[v] = t, v < n) tout[v] = ++t;
        else st.insert(st.end(), {~v, rc[v], lc[v]});
      }
  }
  int lca(int u, int v) const {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    rep(k, 0, lg) if (d >> k & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = lg; k--; )
      if (up[k][u] != up[k][v]) u = up[k][u], v = up[k][v];
    return up[0][u] == up[0][v] ? up[0][u] : -1;
  }
  ll bottleneck(int u, int v) const {
    int a = lca(u, v);
    return a == -1 ? LLONG_MAX : val[a];
  }
  int reach(int u, ll lim) const {
    for (int k = lg; k--; ) if (val[up[k][u]] <= lim) u = up[k][u];
    return u;
  }
};
