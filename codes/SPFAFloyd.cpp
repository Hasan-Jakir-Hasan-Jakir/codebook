struct BellmanFordResult {
  v64 dist;
  vi par, neg_cycle;
};

// src = -1 starts from all vertices at dist 0 to detect any negative cycle.
inline BellmanFordResult bellman_ford(int n, const vai3& edges, int src = -1) {
  v64 dist(n, src == -1 ? 0 : INF);
  vi par(n, -1);
  if (src >= 0) dist[src] = 0;
  int last = -1;
  for (int it = 0; it < n; ++it) {
    last = -1;
    for (auto [u, v, w] : edges) {
      if (dist[u] < INF && dist[u] + w < dist[v]) {
        dist[v] = max(-INF, dist[u] + w);
        par[v] = u;
        last = v;
      }
    }
    if (last == -1) break;
  }
  vi cyc;
  if (last != -1) {
    int x = last;
    for (int i = 0; i < n; ++i) x = par[x];
    for (int cur = x;; cur = par[cur]) {
      cyc.push_back(cur);
      if (cur == x && cyc.size() > 1) break;
    }
    cyc.pop_back();
    reverse(all(cyc));
    for (int it = 0; it < n; ++it) {
      for (auto [u, v, w] : edges) {
        if (dist[u] < INF && (dist[u] == -INF || dist[u] + w < dist[v])) {
          dist[v] = -INF;
        }
      }
    }
  }
  return {dist, par, cyc};
}

inline void floyd_warshall(vv64& d) {
  int n = static_cast<int>(d.size());
  for (int i = 0; i < n; ++i) d[i][i] = min(d[i][i], 0LL);
  for (int k = 0; k < n; ++k)
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j)
        if (d[i][k] < INF && d[k][j] < INF)
          d[i][j] = min(d[i][j], max(-INF, d[i][k] + d[k][j]));
  for (int k = 0; k < n; ++k)
    if (d[k][k] < 0)
      for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
          if (d[i][k] < INF && d[k][j] < INF) d[i][j] = -INF;
}

// Minimum weight simple cycle (>= 3 vertices) in undirected graph; INF if none.
inline i64 floyd_min_cycle(const vv64& w) {
  int n = static_cast<int>(w.size());
  vv64 d = w;
  i64 ans = INF;
  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < k; ++i) {
      for (int j = i + 1; j < k; ++j) {
        if (d[i][j] < INF && w[i][k] < INF && w[k][j] < INF)
          ans = min(ans, d[i][j] + w[i][k] + w[k][j]);
      }
    }
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j)
        if (d[i][k] < INF && d[k][j] < INF)
          d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
  }
  return ans;
}

template <int MAXV>
void transitive_closure(vector<bitset<MAXV>>& g) {
  int n = static_cast<int>(g.size());
  for (int k = 0; k < n; ++k)
    for (int i = 0; i < n; ++i)
      if (g[i][k]) g[i] |= g[k];
}
