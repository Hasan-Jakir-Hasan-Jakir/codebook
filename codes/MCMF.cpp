struct MCMF {
  struct Edge {
    int to, rev;
    i64 cap, cost;
  };
  int n = 0;
  bool has_neg = false;
  vector<vector<Edge>> g;
  v64 pot, dist;
  vi pv, pe;

  explicit MCMF(int n = 0) : n(n), g(n), pot(n, 0), dist(n), pv(n), pe(n) {}

  void add_edge(int u, int v, i64 cap, i64 cost) {
    if (cost < 0) has_neg = true;
    g[u].push_back({v, static_cast<int>(g[v].size()), cap, cost});
    g[v].push_back({u, static_cast<int>(g[u].size()) - 1, 0, -cost});
  }

  // Returns {flow, cost}.
  a64_2 min_cost_flow(int s, int t, i64 maxf = INF, bool stop_if_pos = false) {
    fill(all(pot), 0);
    if (has_neg) {
      fill(all(pot), INF);
      vector<bool> inq(n, false);
      deque<int> q{s};
      pot[s] = 0;
      inq[s] = true;
      while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        inq[u] = false;
        for (const auto& e : g[u]) {
          if (e.cap > 0 && pot[u] + e.cost < pot[e.to]) {
            pot[e.to] = pot[u] + e.cost;
            if (!inq[e.to]) {
              inq[e.to] = true;
              if (!q.empty() && pot[e.to] < pot[q.front()]) q.push_front(e.to);
              else q.push_back(e.to);
            }
          }
        }
      }
    }
    i64 flow = 0, cost = 0;
    using P = pair<i64, int>;
    while (flow < maxf) {
      fill(all(dist), INF);
      dist[s] = 0;
      priority_queue<P, vector<P>, greater<P>> pq;
      pq.push({0, s});
      while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (int i = 0; i < static_cast<int>(g[u].size()); ++i) {
          const auto& e = g[u][i];
          if (e.cap <= 0) continue;
          i64 nd = d + e.cost + pot[u] - pot[e.to];
          if (nd < dist[e.to]) {
            dist[e.to] = nd;
            pv[e.to] = u;
            pe[e.to] = i;
            pq.push({nd, e.to});
          }
        }
      }
      if (dist[t] == INF) break;
      for (int i = 0; i < n; ++i)
        if (dist[i] < INF) pot[i] += dist[i];
      if (stop_if_pos && pot[t] > 0) break;
      i64 f = maxf - flow;
      for (int v = t; v != s; v = pv[v]) f = min(f, g[pv[v]][pe[v]].cap);
      flow += f;
      cost += f * pot[t];
      for (int v = t; v != s; v = pv[v]) {
        auto& e = g[pv[v]][pe[v]];
        e.cap -= f;
        g[v][e.rev].cap += f;
      }
    }
    return {flow, cost};
  }
};
