// Bipartiteness (0-idx, undir): O(V+E).
// Returns {isBip, col (0/1)}.

pair<bool, vi>bipCheck(const vvi & adj) {
  int n = sz(adj);
  vi col(n, - 1);
  for (int i = 0; i<n; ++i) {
    if (col[i] != - 1)continue;
    col[i] = 0;
    vi que{i};
    for (int head = 0; head<sz(que); ++head) {
      int u = que[head];
      for (int v:adj[u])
        if (col[v] == - 1)
          col[v] = col[u] ^ 1, que.push_back(v);
        else if (col[v] == col[u])return{0, {}};}}
  return{1, col};}
// Simple odd cycle in O(V+E), {} if bip.
// Self-loop -> {u}; BFS tree + LCA.

vi oddCycle(const vvi & adj) {
  int n = sz(adj);
  vi col(n, - 1), par(n, - 1), dep(n);
  for (int s = 0; s<n; ++s) {
    if (col[s] != - 1)continue;
    col[s] = 0;
    vi que{s};
    for (int head = 0; head<sz(que); ++head) {
      int u = que[head];
      for (int v:adj[u]) {
        if (u == v)return{u};
        if (col[v] == - 1)
          col[v] = col[u] ^ 1, par[v] = u, dep[v] = dep[u] + 1,
            que.push_back(v);
        else if (col[v] == col[u]) {
          vi pathU, pathV;
          int a = u, b = v;
          while (dep[a]>dep[b])pathU.push_back(a), a = par[a];
          while (dep[b]>dep[a])pathV.push_back(b), b = par[b];
          while (a != b)
            pathU.push_back(a), a = par[a], pathV.push_back(b),
              b = par[b];
          pathU.push_back(a);
          pathU.insert(end(pathU), pathV.rbegin(),
            pathV.rend());
          return pathU;}}}}
  return{};}
// Simple even cycle in O(V+E), {} if none.
// Multi-edge -> {u, v}.

vi evenCycle(const vvi & adj) {
  int n = sz(adj), timer = 0;
  vi seen(n, - 1);
  vvi simAdj(n);
  for (int u = 0; u<n; ++u)
    for (int v:adj[u]) {
      if (u == v)continue;
      if (seen[v] == u)return{u, v};
      seen[v] = u, simAdj[u].push_back(v);}
  vi tin(n, - 1), par(n, - 1), dep(n), coverId(n, - 1);
  vi ans;
  vpii backEdges;
  auto path = [ & ](int a, int b) {
    vi res;
    for (; a != b; a = par[a])res.push_back(a);
    return res.push_back(b), res;};
  auto dfs = [ & ](auto & self, int u)->bool {
    tin[u] = timer++;
    for (int v:simAdj[u]) {
      if (v == par[u])continue;
      if (tin[v] == - 1) {
        par[v] = u, dep[v] = dep[u] + 1;
        if (self(self, v))return 1;
      }else if (tin[v]<tin[u]) {
        if ((dep[u] - dep[v] + 1) % 2 == 0)
          return ans = path(u, v), 1;
        int edgeId = sz(backEdges);
        backEdges.push_back({u, v});
        for (int w = u; w != v; w = par[w]) {
          // Overlapping odd cycles -> even.
          if (coverId[w] != - 1) {
            auto[u1, v1] = backEdges[coverId[w]];
            int u2 = u, v2 = v, a = u1, b = u2;
            while (dep[a]>dep[b])a = par[a];
            while (dep[b]>dep[a])b = par[b];
            while (a != b)a = par[a], b = par[b];
            if (dep[v1]<dep[v2])swap(u1, u2), swap(v1, v2);
            ans = path(u2, a);
            vi pathU1 = path(u1, a);
            vi pathV = path(v1, v2);
            ans.insert(end(ans), pathU1.rbegin() + 1,
              pathU1.rend());
            ans.insert(end(ans), all(pathV));
            return 1;}
          coverId[w] = edgeId;}}}
    return 0;};
  for (int i = 0; i<n; ++i)
    if (tin[i] == - 1 && dfs(dfs, i))return ans;
  return{};}
// Unweighted girth: O(V(V+E)) time, O(V) mem.
// Loop -> 1, multi -> 2, acyclic -> -1.

int girth(const vvi & adj) {
  int n = sz(adj), ans = n + 3;
  vi seen(n, - 1), dist(n), par(n);
  for (int u = 0; u<n; ++u)
    for (int v:adj[u]) {
      if (u == v)return 1;
      if (seen[v] == u)ans = 2;
      seen[v] = u;}
  if (ans <= 2)return ans;
  for (int s = 0; s<n; ++s) {
    fill(all(dist), - 1), fill(all(par), - 1);
    dist[s] = 0;
    vi que{s};
    for (int head = 0; head<sz(que); ++head) {
      int u = que[head];
      // Prune BFS beyond half current best.
      if (2 * dist[u] + 1 >= ans)break;
      for (int v:adj[u])
        if (dist[v] == - 1)
          dist[v] = dist[u] + 1, par[v] = u, que.push_back(v);
        else if (v != par[u])
          ans = min(ans, dist[u] + dist[v] + 1);}}
  return ans>n? - 1:ans;}
