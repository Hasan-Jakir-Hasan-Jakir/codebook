// Dijkstra (w>=0, 0-idx): O((V+E)log V).
// adj[u]={v,w}; O(V+E) mem; {dist,par}.
// INF=unreach; par=-1 at src/unreach.

pair<vll, vi>dijkstra(const vvpii & adj, int src) {
  int n = sz(adj);
  vll dist(n, INF);
  vi par(n, - 1);
  priority_queue<pll, vpll, greater<>>pq;
  pq.push({dist[src] = 0, src});
  while (!pq.empty()) {
    auto[distU, u] = pq.top();
    pq.pop();
    if (distU != dist[u])continue;
    for (auto[v, wt]:adj[u])
      if (distU + wt<dist[v])
        pq.push({dist[v] = distU + wt, v}), par[v] = u;}
  return{dist, par};}
// 0-1 BFS (w in {0, 1}): O(V + E) time, O(V).
// Returns dist (INF if unreachable).

vll bfs01(const vvpii & adj, int src) {
  int n = sz(adj);
  vll dist(n, INF);
  deque<int>dq{src};
  dist[src] = 0;
  while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();
    for (auto[v, wt]:adj[u])
      if (dist[u] + wt<dist[v]) {
        dist[v] = dist[u] + wt;
        if (wt)dq.push_back(v);else dq.push_front(v);}}
  return dist;}
