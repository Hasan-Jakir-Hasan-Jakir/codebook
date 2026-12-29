/* Description: Iterative 2-coloring (bipartiteness check) with
 * simple odd-cycle extraction, plus simple cycle finding in
 * undirected and directed 0-indexed graphs. Handles self-loops
 * (len 1), multi-edges (len 2 undirected), and disconnected
 * graphs without recursion (no stack overflow).
 * Usage:
 *  auto [ok, v] = bipartite(g); // ok: colors; else: odd cycle
 *  vi cu = undirCycle(g);       // empty if forest
 *  vi cd = dirCycle(dg);        // empty if DAG (in order)
 * Time: O(V + E). Space: O(V). */
pair<bool, vi> bipartite(const V<vi> &g) {
  int n = sz(g);
  vi col(n, -1), par(n, -1), q; q.reserve(n);
  rep(s, 0, n) if (col[s] == -1) {
    col[s] = 0; q.assign(1, s);
    rep(i, 0, sz(q)) for (int u = q[i]; int v : g[u]) {
      if (col[v] == -1)
        col[v] = col[u] ^ 1, par[v] = u, q.push_back(v);
      else if (col[v] == col[u]) {
        vi l, r;
        int a = u, b = v;
        while (a != b)
          l.push_back(a), r.push_back(b),
            a = par[a], b = par[b];
        l.push_back(a);
        l.insert(end(l), r.rbegin(), r.rend());
        return {false, l};
  }}}
  return {true, col};
}
vi undirCycle(const V<vi> &g) {
  int n = sz(g);
  vi dep(n, -1), par(n, -1), q; q.reserve(n);
  rep(s, 0, n) if (dep[s] == -1) {
    dep[s] = 0; q.assign(1, s);
    rep(i, 0, sz(q)) {
      int u = q[i], skip = 1;
      for (int v : g[u]) {
        if (v == par[u] && skip) { skip = 0; continue; }
        if (dep[v] == -1) {
          dep[v] = dep[u] + 1, par[v] = u, q.push_back(v);
          continue;
        }
        vi l, r;
        int a = u, b = v;
        while (a != b)
          dep[a] >= dep[b] ? (l.push_back(a), a = par[a])
                           : (r.push_back(b), b = par[b]);
        l.push_back(a);
        l.insert(end(l), r.rbegin(), r.rend());
        return l;
  }}}
  return {};
}
vi dirCycle(const V<vi> &g) {
  int n = sz(g);
  vi col(n), par(n, -1), it(n), st;
  rep(s, 0, n) if (!col[s]) {
    col[s] = 1; st.assign(1, s);
    while (!st.empty()) {
      int u = st.back();
      if (it[u] == sz(g[u])) {
        col[u] = 2, st.pop_back(); continue;
      }
      int v = g[u][it[u]++];
      if (!col[v]) col[v] = 1, par[v] = u, st.push_back(v);
      else if (col[v] == 1) {
        vi c;
        for (int x = u; x != v; x = par[x]) c.push_back(x);
        c.push_back(v); reverse(all(c));
        return c;
  }}}
  return {};
}