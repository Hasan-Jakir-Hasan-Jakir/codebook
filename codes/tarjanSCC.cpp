// Tarjan SCC on directed graph (0-indexed).
// O(V + E) time/space; comp[] in topo order
// (u -> v implies comp[u] <= comp[v]).
struct SCC {
  int n = 0, timer = 0, comps = 0;
  vi tin, low, comp, stk;

  SCC(const vvi & adj = {}) {build(adj);}

  void build(const vvi & adj) {
    n = sz(adj), timer = comps = 0;
    tin = comp = vi(n, - 1), low = vi(n, 0), stk.clear();
    auto dfs = [ & ](auto & self, int u)->void {
      tin[u] = low[u] = timer++;
      stk.push_back(u);
      for (int v:adj[u])
        if (tin[v] == - 1) {
          self(self, v);
          low[u] = min(low[u], low[v]);
        }else if (comp[v] == - 1)low[u] = min(low[u], tin[v]);
      if (low[u] == tin[u]) {
        for (int v = - 1; v != u;) {
          v = stk.back();
          stk.pop_back();
          comp[v] = comps;}
        ++comps;}};
    for (int i = 0; i<n; ++i)if (tin[i] == - 1)dfs(dfs, i);
    // Reverse Tarjan IDs into topo order.
    for (int & c:comp)c = comps - 1 - c;}
  // Deduplicated SCC DAG in topo order.

  vvi dag(const vvi & adj)const {
    vvi dagAdj(comps);
    for (int u = 0; u<n; ++u)
      for (int v:adj[u])
        if (comp[u] != comp[v])
          dagAdj[comp[u]].push_back(comp[v]);
    for (auto & row:dagAdj) {
      sort(all(row));
      row.erase(unique(all(row)), end(row));}
    return dagAdj;}};
