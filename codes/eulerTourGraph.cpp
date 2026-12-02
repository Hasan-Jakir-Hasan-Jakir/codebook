// Hierholzer Euler path/circuit (0-indexed).
// O(V+E); handles multi-edges/loops/isolated.
// Returns {verts,eids} or {}; s=-1 auto-picks.

pair<vi, vi>eulerDir(int n, const vpii & edges, int s = - 1) {
  int m = sz(edges);
  if (!m)return{s >= 0?vi{s}:n?vi{0}:vi{}, {}};
  vi inDeg(n, 0), outDeg(n, 0), ptr(n, 0), verts;
  vi edgeIds;
  vvpii adj(n);
  for (int i = 0; i<m; ++i) {
    auto[u, v] = edges[i];
    ++outDeg[u], ++inDeg[v];
    adj[u].push_back({v, i});}
  int src = - 1, plus1 = 0, minus1 = 0;
  for (int i = 0; i<n; ++i) {
    int diff = outDeg[i] - inDeg[i];
    if (diff == 1)++plus1, src = i;
    else if (diff == - 1)++minus1;else if (diff)return{};}
  if (plus1 != minus1 || plus1>1)return{};
  if (s >= 0) {
    if ((plus1 && s != src) || !outDeg[s])return{};
    src = s;
  }else if (!plus1)
    for (int i = 0; i<n; ++i)
      if (outDeg[i]) {
        src = i;
        break;}
  vpii stk{{src, - 1}};
  while (!stk.empty()) {
    auto[u, inEdge] = stk.back();
    if (ptr[u]<sz(adj[u])) {
      auto[v, id] = adj[u][ptr[u]++];
      stk.push_back({v, id});
    }else {
      stk.pop_back(), verts.push_back(u);
      if (inEdge >= 0)edgeIds.push_back(inEdge);}}
  // Fail if edges span multiple components.
  if (sz(edgeIds) != m)return{};
  reverse(all(verts)), reverse(all(edgeIds));
  return{verts, edgeIds};}
// Undirected Euler path/circuit; O(V+E).

pair<vi,
  vi>eulerUndir(int n, const vpii & edges, int s = - 1) {
  int m = sz(edges);
  if (!m)return{s >= 0?vi{s}:n?vi{0}:vi{}, {}};
  vi deg(n, 0), used(m, 0), ptr(n, 0), verts;
  vi edgeIds;
  vvpii adj(n);
  for (int i = 0; i<m; ++i) {
    auto[u, v] = edges[i];
    ++deg[u], ++deg[v];
    adj[u].push_back({v, i});
    if (u != v)adj[v].push_back({u, i});}
  int odd = 0, src = - 1;
  for (int i = 0; i<n; ++i)
    if (deg[i] & 1) {
      ++odd;
      if (src<0)src = i;}
  if (odd && odd != 2)return{};
  if (s >= 0) {
    if ((odd && !(deg[s] & 1)) || !deg[s])return{};
    src = s;
  }else if (!odd)
    for (int i = 0; i<n; ++i)
      if (deg[i]) {
        src = i;
        break;}
  vpii stk{{src, - 1}};
  while (!stk.empty()) {
    auto[u, inEdge] = stk.back();
    while (ptr[u]<sz(adj[u]) && used[adj[u][ptr[u]].second])
      ++ptr[u];
    if (ptr[u]<sz(adj[u])) {
      auto[v, id] = adj[u][ptr[u]++];
      used[id] = 1, stk.push_back({v, id});
    }else {
      stk.pop_back(), verts.push_back(u);
      if (inEdge >= 0)edgeIds.push_back(inEdge);}}
  if (sz(edgeIds) != m)return{};
  reverse(all(verts)), reverse(all(edgeIds));
  return{verts, edgeIds};}
