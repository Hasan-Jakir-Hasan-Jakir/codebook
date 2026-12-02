// Virtual tree on k nodes in O(k log k).
// Returns {verts, adj}; verts[0] is root,
// edges {childIdx, dist} (0-idx in verts).

pair<vi, vvpii>virtualTree(const LCA & lca, vi nodes) {
  auto cmp = [ & ](int u, int v) {
    return lca.tin[u]<lca.tin[v];};
  sort(all(nodes), cmp);
  nodes.erase(unique(all(nodes)), end(nodes));
  int k = sz(nodes);
  vi verts = nodes;
  // Adjacent tin-sorted pairs give all LCAs.
  for (int i = 0; i + 1<k; ++i)
    verts.push_back(lca.lca(nodes[i], nodes[i + 1]));
  sort(all(verts), cmp);
  verts.erase(unique(all(verts)), end(verts));
  int m = sz(verts);
  vvpii adj(m);
  vi stk{0};
  for (int i = 1; i<m; ++i) {
    while (!lca.isAnc(verts[stk.back()], verts[i]))
      stk.pop_back();
    int par = stk.back();
    int len = lca.dep[verts[i]] - lca.dep[verts[par]];
    adj[par].push_back({i, len});
    stk.push_back(i);}
  return{verts, adj};}
