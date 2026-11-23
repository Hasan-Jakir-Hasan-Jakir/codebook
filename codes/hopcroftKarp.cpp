struct HopcroftKarp {
  int nL = 0, nR = 0;
  vvi adj;
  vi matchL, matchR, dist;

  HopcroftKarp(int nL = 0, int nR = 0)
      : nL(nL), nR(nR), adj(nL), matchL(nL, -1), matchR(nR, -1), dist(nL) {}

  void add_edge(int u, int v) { adj[u].push_back(v); }

  bool bfs() {
    vi q;
    for (int u = 0; u < nL; ++u) {
      if (matchL[u] == -1) {
        dist[u] = 0;
        q.push_back(u);
      } else {
        dist[u] = -1;
      }
    }
    bool found = false;
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      for (int v : adj[u]) {
        int u2 = matchR[v];
        if (u2 == -1) {
          found = true;
        } else if (dist[u2] == -1) {
          dist[u2] = dist[u] + 1;
          q.push_back(u2);
        }
      }
    }
    return found;
  }

  bool dfs(int u) {
    for (int v : adj[u]) {
      int u2 = matchR[v];
      if (u2 == -1 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
        matchL[u] = v;
        matchR[v] = u;
        return true;
      }
    }
    dist[u] = -1;
    return false;
  }

  int max_matching() {
    int ans = 0;
    while (bfs()) {
      for (int u = 0; u < nL; ++u)
        if (matchL[u] == -1 && dfs(u)) ++ans;
    }
    return ans;
  }

  pair<vi, vi> min_vertex_cover() const {
    vector<bool> visL(nL, false), visR(nR, false);
    vi q;
    for (int u = 0; u < nL; ++u) {
      if (matchL[u] == -1) {
        visL[u] = true;
        q.push_back(u);
      }
    }
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      for (int v : adj[u]) {
        if (!visR[v] && matchL[u] != v) {
          visR[v] = true;
          if (matchR[v] != -1 && !visL[matchR[v]]) {
            visL[matchR[v]] = true;
            q.push_back(matchR[v]);
          }
        }
      }
    }
    vi covL, covR;
    for (int u = 0; u < nL; ++u)
      if (!visL[u]) covL.push_back(u);
    for (int v = 0; v < nR; ++v)
      if (visR[v]) covR.push_back(v);
    return {covL, covR};
  }

  pair<vi, vi> max_independent_set() const {
    auto [covL, covR] = min_vertex_cover();
    vector<bool> inL(nL, true), inR(nR, true);
    for (int u : covL) inL[u] = false;
    for (int v : covR) inR[v] = false;
    vi misL, misR;
    for (int u = 0; u < nL; ++u)
      if (inL[u]) misL.push_back(u);
    for (int v = 0; v < nR; ++v)
      if (inR[v]) misR.push_back(v);
    return {misL, misR};
  }
};
