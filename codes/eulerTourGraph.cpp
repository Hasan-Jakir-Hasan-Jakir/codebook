// Returns {vertices, edge_ids}; empty if no Eulerian path/circuit exists.
inline pair<vi, vi> euler_directed(int n, const vai2& edges, int start = -1) {
  int m = static_cast<int>(edges.size());
  if (m == 0) {
    if (start != -1) return {{start}, {}};
    return n > 0 ? pair<vi, vi>{{0}, {}} : pair<vi, vi>{{}, {}};
  }
  vi in(n, 0), out(n, 0);
  vector<vai2> adj(n);
  for (int i = 0; i < m; ++i) {
    auto [u, v] = edges[i];
    ++out[u];
    ++in[v];
    adj[u].push_back({v, i});
  }
  int src = -1, cp1 = 0, cm1 = 0;
  for (int i = 0; i < n; ++i) {
    int d = out[i] - in[i];
    if (d == 1) {
      ++cp1;
      src = i;
    } else if (d == -1) {
      ++cm1;
    } else if (d != 0) {
      return {};
    }
  }
  if (!((cp1 == 0 && cm1 == 0) || (cp1 == 1 && cm1 == 1))) return {};
  if (start != -1) {
    if ((cp1 == 1 && start != src) || out[start] == 0) return {};
    src = start;
  } else if (cp1 == 0) {
    for (int i = 0; i < n; ++i) {
      if (out[i] > 0) {
        src = i;
        break;
      }
    }
  }
  vi ptr(n, 0), verts, eids;
  verts.reserve(m + 1);
  eids.reserve(m);
  vai2 st{{src, -1}};
  while (!st.empty()) {
    auto [u, pe] = st.back();
    if (ptr[u] < static_cast<int>(adj[u].size())) {
      auto [v, eid] = adj[u][ptr[u]++];
      st.push_back({v, eid});
    } else {
      st.pop_back();
      verts.push_back(u);
      if (pe != -1) eids.push_back(pe);
    }
  }
  if (static_cast<int>(eids.size()) != m) return {};
  reverse(all(verts));
  reverse(all(eids));
  return {verts, eids};
}

// Returns {vertices, edge_ids}; empty if no Eulerian path/circuit exists.
inline pair<vi, vi> euler_undirected(int n, const vai2& edges, int start = -1) {
  int m = static_cast<int>(edges.size());
  if (m == 0) {
    if (start != -1) return {{start}, {}};
    return n > 0 ? pair<vi, vi>{{0}, {}} : pair<vi, vi>{{}, {}};
  }
  vi deg(n, 0);
  vector<vai2> adj(n);
  for (int i = 0; i < m; ++i) {
    auto [u, v] = edges[i];
    ++deg[u];
    ++deg[v];
    adj[u].push_back({v, i});
    if (u != v) adj[v].push_back({u, i});
  }
  int odd = 0, src = -1;
  for (int i = 0; i < n; ++i) {
    if (deg[i] & 1) {
      ++odd;
      if (src == -1) src = i;
    }
  }
  if (odd != 0 && odd != 2) return {};
  if (start != -1) {
    if ((odd == 2 && deg[start] % 2 == 0) || deg[start] == 0) return {};
    src = start;
  } else if (odd == 0) {
    for (int i = 0; i < n; ++i) {
      if (deg[i] > 0) {
        src = i;
        break;
      }
    }
  }
  vector<bool> used(m, false);
  vi ptr(n, 0), verts, eids;
  verts.reserve(m + 1);
  eids.reserve(m);
  vai2 st{{src, -1}};
  while (!st.empty()) {
    auto [u, pe] = st.back();
    while (ptr[u] < static_cast<int>(adj[u].size()) &&
           used[adj[u][ptr[u]][1]]) {
      ++ptr[u];
    }
    if (ptr[u] < static_cast<int>(adj[u].size())) {
      auto [v, eid] = adj[u][ptr[u]++];
      used[eid] = true;
      st.push_back({v, eid});
    } else {
      st.pop_back();
      verts.push_back(u);
      if (pe != -1) eids.push_back(pe);
    }
  }
  if (static_cast<int>(eids.size()) != m) return {};
  reverse(all(verts));
  reverse(all(eids));
  return {verts, eids};
}
