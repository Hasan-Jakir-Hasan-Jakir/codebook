inline pair<v64, vi> dijkstra(const vvai2& adj, int src) {
  int n = static_cast<int>(adj.size());
  v64 dist(n, INF);
  vi par(n, -1);
  using P = pair<i64, int>;
  priority_queue<P, vector<P>, greater<P>> pq;
  dist[src] = 0;
  pq.push({0, src});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u]) continue;
    for (auto [v, w] : adj[u]) {
      if (d + w < dist[v]) {
        dist[v] = d + w;
        par[v] = u;
        pq.push({dist[v], v});
      }
    }
  }
  return {dist, par};
}

inline v64 bfs01(const vvai2& adj, int src) {
  int n = static_cast<int>(adj.size());
  v64 dist(n, INF);
  deque<int> dq;
  dist[src] = 0;
  dq.push_back(src);
  while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();
    for (auto [v, w] : adj[u]) {
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        if (w == 0) dq.push_front(v);
        else dq.push_back(v);
      }
    }
  }
  return dist;
}
