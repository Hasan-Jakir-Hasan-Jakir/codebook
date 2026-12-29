/* Description: Single/multi-source Dijkstra (weights >= 0) and
 * 0-1 BFS (weights in {0, 1}) on 0-indexed directed graphs,
 * with path reconstruction. Unreachable nodes get dist = INF
 * (LLONG_MAX for dijkstra, INT_MAX for bfs01). Overflow-safe
 * relaxation; assumes shortest path < INF.
 * Usage:
 *  // g[u] holds {v, w} (pair<int, W> for dijkstra, pii bfs01)
 *  auto [d, par] = dijkstra(g, {s});
 *  auto [d0, p0] = bfs01(g01, {s1, s2});
 *  vi path = restorePath(t, d, par); // empty if unreachable
 * Time: Dijkstra O((V + E) log V), 0-1 BFS O(V + E).
 * Space: O(V + E). */
constexpr ll INF = LLONG_MAX;
template<class W = ll>
pair<V<ll>, vi> dijkstra(const V<V<pair<int, W>>> &g,
                         const vi &srcs) {
  int n = sz(g);
  V<ll> d(n, INF);
  vi par(n, -1);
  priority_queue<pll, V<pll>, greater<>> pq;
  for (int s : srcs)
    if (0 <= s && s < n && d[s]) d[s] = 0, pq.push({0, s});
  while (!pq.empty()) {
    auto [du, u] = pq.top();
    pq.pop();
    if (du != d[u]) continue;
    for (auto [v, w] : g[u])
      if (ll(w) < d[v] - du)
        d[v] = du + w, par[v] = u, pq.push({d[v], v});
  }
  return {d, par};
}
pair<vi, vi> bfs01(const V<V<pii>> &g, const vi &srcs) {
  int n = sz(g);
  vi d(n, INT_MAX), par(n, -1);
  deque<int> dq;
  for (int s : srcs)
    if (0 <= s && s < n && d[s]) d[s] = 0, dq.push_front(s);
  while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();
    for (auto [v, w] : g[u])
      if (d[u] + w < d[v]) {
        d[v] = d[u] + w, par[v] = u;
        w ? dq.push_back(v) : dq.push_front(v);
      }
  }
  return {d, par};
}
template<class T>
vi restorePath(int t, const V<T> &d, const vi &par) {
  if (t < 0 || t >= sz(d) || d[t] == numeric_limits<T>::max())
    return {};
  vi p;
  for (int u = t; u != -1; u = par[u]) p.push_back(u);
  reverse(all(p));
  return p;
}