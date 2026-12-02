// Undirected bridges, cut verts, 2-ECC & BCC.
// 0-indexed, O(V + E) time/space; skips loops,
// handles multi-edges via edge id.
struct BridgesBCC {
  int n = 0, eccCnt = 0;
  vi isBridge, isArt, ecc;
  vpii bridges;
  vvi bcc, bct;

  BridgesBCC(int numV = 0, const vpii & edges = {}) {
    build(numV, edges);}

  void build(int numV, const vpii & edges) {
    n = numV, eccCnt = 0;
    int m = sz(edges), timer = 0;
    vvpii adj(n);
    for (int i = 0; i<m; ++i) {
      auto[u, v] = edges[i];
      if (u != v)
        adj[u].push_back({v, i}), adj[v].push_back({u, i});}
    isBridge.assign(m, 0), isArt.assign(n, 0);
    ecc.assign(n, - 1);
    bridges.clear(), bcc.clear();
    vi tin(n, - 1), low(n, 0), vStk, eStk;
    auto dfs = [ & ](auto & self, int u, int parEdge)->void {
      tin[u] = low[u] = timer++;
      vStk.push_back(u), eStk.push_back(u);
      int children = 0;
      for (auto[v, id]:adj[u]) {
        if (id == parEdge)continue;
        if (tin[v] != - 1)low[u] = min(low[u], tin[v]);
        else {
          ++children, self(self, v, id);
          low[u] = min(low[u], low[v]);
          if (low[v]>tin[u])
            isBridge[id] = 1, bridges.push_back(edges[id]);
          if (low[v] >= tin[u]) {
            if (parEdge != - 1)isArt[u] = 1;
            vi block{u};
            for (int w = - 1; w != v;)
              w = vStk.back(), vStk.pop_back(),
                block.push_back(w);
            bcc.push_back(move(block));}}}
      if (parEdge == - 1) {
        if (children>1)isArt[u] = 1;
        if (!children)bcc.push_back({u});
        vStk.pop_back();}
      if (low[u] == tin[u]) {
        for (int w = - 1; w != u;)
          w = eStk.back(), eStk.pop_back(), ecc[w] = eccCnt;
        ++eccCnt;}};
    for (int i = 0; i<n; ++i)
      if (tin[i] == - 1)dfs(dfs, i, - 1);
    // BCT: verts [0..n), blocks [n..n+sz(bcc)).
    int bccCnt = sz(bcc);
    bct.assign(n + bccCnt, {});
    for (int blk = 0; blk<bccCnt; ++blk)
      for (int u:bcc[blk])
        bct[u].push_back(n + blk),
          bct[n + blk].push_back(u);}};
