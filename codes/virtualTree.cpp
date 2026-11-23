// Requires: LCALift.cpp
// Returns {verts, directed_adj}; verts[0] is root, edges are {child_idx, dist}.
inline pair<vi, vvai2> build_virtual_tree(const LCA& lca, vi nodes) {
  auto cmp = [&](int u, int v) { return lca.tin[u] < lca.tin[v]; };
  sort(all(nodes), cmp);
  nodes.erase(unique(all(nodes)), nodes.end());
  if (nodes.empty()) return {{}, {}};
  int k = static_cast<int>(nodes.size());
  vi verts = nodes;
  verts.reserve(2 * k);
  for (int i = 0; i + 1 < k; ++i) verts.push_back(lca.lca(nodes[i], nodes[i + 1]));
  sort(all(verts), cmp);
  verts.erase(unique(all(verts)), verts.end());
  int m = static_cast<int>(verts.size());
  vvai2 adj(m);
  vi st{0};
  for (int i = 1; i < m; ++i) {
    while (!lca.is_anc(verts[st.back()], verts[i])) st.pop_back();
    int p = st.back();
    int w = lca.dep[verts[i]] - lca.dep[verts[p]];
    adj[p].push_back({i, w});
    st.push_back(i);
  }
  return {verts, adj};
}
