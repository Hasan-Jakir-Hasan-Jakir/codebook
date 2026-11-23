struct Dinic {
  struct Edge {
    int to, rev;
    i64 cap;
  };
  int n = 0;
  vector<vector<Edge>> g;
  vi lvl, ptr;
  vai2 orig_edges;

  explicit Dinic(int n = 0) : n(n), g(n), lvl(n), ptr(n) {}

  int add_edge(int u, int v, i64 cap) {
    int idx = static_cast<int>(g[u].size());
    g[u].push_back({v, static_cast<int>(g[v].size()), cap});
    g[v].push_back({u, idx, 0});
    orig_edges.push_back({u, idx});
    return idx;
  }

  bool bfs(int s, int t) {
    fill(all(lvl), -1);
    lvl[s] = 0;
    vi q{s};
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      for (const auto& e : g[u]) {
        if (e.cap > 0 && lvl[e.to] == -1) {
          lvl[e.to] = lvl[u] + 1;
          q.push_back(e.to);
        }
      }
    }
    return lvl[t] != -1;
  }

  i64 dfs(int u, int t, i64 pushed) {
    if (pushed == 0 || u == t) return pushed;
    for (int& cid = ptr[u]; cid < static_cast<int>(g[u].size()); ++cid) {
      auto& e = g[u][cid];
      if (e.cap == 0 || lvl[e.to] != lvl[u] + 1) continue;
      i64 tr = dfs(e.to, t, min(pushed, e.cap));
      if (tr == 0) continue;
      e.cap -= tr;
      g[e.to][e.rev].cap += tr;
      return tr;
    }
    return 0;
  }

  i64 max_flow(int s, int t) {
    i64 flow = 0;
    while (bfs(s, t)) {
      fill(all(ptr), 0);
      while (i64 pushed = dfs(s, t, INF)) flow += pushed;
    }
    return flow;
  }

  vector<bool> min_cut_side(int s) const {
    vector<bool> vis(n, false);
    vis[s] = true;
    vi q{s};
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      for (const auto& e : g[u]) {
        if (e.cap > 0 && !vis[e.to]) {
          vis[e.to] = true;
          q.push_back(e.to);
        }
      }
    }
    return vis;
  }

  vai2 min_cut_edges(int s) const {
    auto vis = min_cut_side(s);
    vai2 cut;
    for (auto [u, idx] : orig_edges) {
      int v = g[u][idx].to;
      if (vis[u] && !vis[v]) cut.push_back({u, v});
    }
    return cut;
  }
};
