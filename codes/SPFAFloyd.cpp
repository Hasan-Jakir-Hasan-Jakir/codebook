// Bellman-Ford {u,v,wt} (0-idx): O(VE), O(V).
// INF=unreach, -INF=neg cyc; src=-1 all=0.
// Returns {dist, par, cyc}.

tuple<vll, vi,
  vi>bellmanFord(int n, const vector<tuple<int, int,
  ll>> & edges, int src = - 1) {
  vll dist(n, src<0?0:INF);
  vi par(n, - 1), cyc;
  if (src >= 0)dist[src] = 0;
  int last = - 1;
  for (int i = 0; i<n; ++i) {
    last = - 1;
    for (auto[u, v, wt]:edges)
      if (dist[u]<INF && dist[u] + wt<dist[v])
        dist[v] = max(- INF, dist[u] + wt), par[v] = u,
          last = v;
    if (last<0)break;}
  if (last >= 0) {
    int cur = last;
    // Walk n steps via par to enter cycle.
    for (int i = 0; i<n; ++i)cur = par[cur];
    for (int v = cur; v != cur || cyc.empty(); v = par[v])
      cyc.push_back(v);
    reverse(all(cyc));
    for (int i = 0; i<n; ++i)
      for (auto[u, v, wt]:edges)
        if (dist[u]<INF &&
          (dist[u] == - INF || dist[u] + wt<dist[v]))
          dist[v] = - INF;}
  return{dist, par, cyc};}
// SPFA from src (0-idx); {} on neg cycle.
// Avg fast; worst O(VE) time, O(V) space.

vll spfa(const vvpii & adj, int src) {
  int n = sz(adj);
  vll dist(n, INF);
  vi len(n, 0), inq(n, 0);
  queue<int>que;
  dist[src] = 0, inq[src] = 1, que.push(src);
  while (!que.empty()) {
    int u = que.front();
    que.pop();
    inq[u] = 0;
    for (auto[v, wt]:adj[u])
      if (dist[u] + wt<dist[v]) {
        dist[v] = dist[u] + wt;
        if ((len[v] = len[u] + 1) >= n)return{};
        if (!inq[v])inq[v] = 1, que.push(v);}}
  return dist;}
// All-pairs in-place: O(V^3) time, O(1) aux.
// Clamps diag <= 0; -INF if via neg cycle.

void floydWarshall(vvll & dist) {
  int n = sz(dist);
  for (int i = 0; i<n; ++i)dist[i][i] = min(dist[i][i], 0LL);
  for (int k = 0; k<n; ++k)
    for (int i = 0; i<n; ++i)
      for (int j = 0; j<n; ++j)
        if (dist[i][k]<INF && dist[k][j]<INF)
          dist[i][j] = min(dist[i][j],
            max(- INF, dist[i][k] + dist[k][j]));
  for (int k = 0; k<n; ++k)
    if (dist[k][k]<0)
      for (int i = 0; i<n; ++i)
        for (int j = 0; j<n; ++j)
          if (dist[i][k]<INF && dist[k][j]<INF)
            dist[i][j] = - INF;}
// Min simple cycle (>=3) in undir graph.
// O(V^3) time, O(V^2) space; INF if acyclic.

ll minCycleUndir(const vvll & wt) {
  int n = sz(wt);
  vvll dist = wt;
  ll ans = INF;
  for (int k = 0; k<n; ++k) {
    // Cycle via k and intermediates < k.
    for (int i = 0; i<k; ++i)
      for (int j = i + 1; j<k; ++j)
        if (dist[i][j]<INF && wt[i][k]<INF && wt[k][j]<INF)
          ans = min(ans, dist[i][j] + wt[i][k] + wt[k][j]);
    for (int i = 0; i<n; ++i)
      for (int j = 0; j<n; ++j)
        if (dist[i][k]<INF && dist[k][j]<INF)
          dist[i][j] = min(dist[i][j],
            dist[i][k] + dist[k][j]);}
  return ans;}
