inline pair<bool, vi> bipartite_check(const vvi& adj) {
  int n = static_cast<int>(adj.size());
  vi col(n, -1);
  for (int i = 0; i < n; ++i) {
    if (col[i] != -1) continue;
    col[i] = 0;
    vi q{i};
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      for (int v : adj[u]) {
        if (col[v] == -1) {
          col[v] = col[u] ^ 1;
          q.push_back(v);
        } else if (col[v] == col[u]) {
          return {false, {}};
        }
      }
    }
  }
  return {true, col};
}

inline vi find_odd_cycle(const vvi& adj) {
  int n = static_cast<int>(adj.size());
  vi col(n, -1), par(n, -1), dep(n, 0);
  for (int s = 0; s < n; ++s) {
    if (col[s] != -1) continue;
    col[s] = 0;
    vi q{s};
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      for (int v : adj[u]) {
        if (u == v) return {u};
        if (col[v] == -1) {
          col[v] = col[u] ^ 1;
          par[v] = u;
          dep[v] = dep[u] + 1;
          q.push_back(v);
        } else if (col[v] == col[u]) {
          vi left, right;
          int a = u, b = v;
          while (dep[a] > dep[b]) left.push_back(a), a = par[a];
          while (dep[b] > dep[a]) right.push_back(b), b = par[b];
          while (a != b) {
            left.push_back(a), a = par[a];
            right.push_back(b), b = par[b];
          }
          left.push_back(a);
          reverse(all(right));
          left.insert(left.end(), all(right));
          return left;
        }
      }
    }
  }
  return {};
}

// Finds any simple even cycle in O(V + E), or empty if none exists.
inline vi find_even_cycle(const vvi& adj) {
  int n = static_cast<int>(adj.size());
  vi seen(n, -1);
  vvi g(n);
  for (int u = 0; u < n; ++u) {
    for (int v : adj[u]) {
      if (u == v) continue;
      if (seen[v] == u) return {u, v};
      seen[v] = u;
      g[u].push_back(v);
    }
  }
  vi tin(n, -1), par(n, -1), dep(n, 0), cover(n, -1);
  vai2 back_edges;
  int timer = 0;
  vi ans;

  auto tree_path = [&](int a, int b) {
    vi p;
    for (int x = a; x != b; x = par[x]) p.push_back(x);
    p.push_back(b);
    return p;
  };

  auto dfs = [&](auto& self, int u) -> bool {
    tin[u] = timer++;
    for (int v : g[u]) {
      if (v == par[u]) continue;
      if (tin[v] == -1) {
        par[v] = u;
        dep[v] = dep[u] + 1;
        if (self(self, v)) return true;
      } else if (tin[v] < tin[u]) {
        if ((dep[u] - dep[v] + 1) % 2 == 0) {
          ans = tree_path(u, v);
          return true;
        }
        int id = static_cast<int>(back_edges.size());
        back_edges.push_back({u, v});
        for (int x = u; x != v; x = par[x]) {
          if (cover[x] != -1) {
            auto [u1, v1] = back_edges[cover[x]];
            int u2 = u, v2 = v;
            int a = u1, b = u2;
            while (dep[a] > dep[b]) a = par[a];
            while (dep[b] > dep[a]) b = par[b];
            while (a != b) a = par[a], b = par[b];
            int bot = a;
            if (dep[v1] < dep[v2]) swap(u1, u2), swap(v1, v2);
            // dep[v1] >= dep[v2]: path u2 -> bot -> u1 -> v1 -> v2
            vi p1 = tree_path(u2, bot);
            vi p2 = tree_path(u1, bot);
            p2.pop_back();
            reverse(all(p2));
            vi p3 = tree_path(v1, v2);
            ans = move(p1);
            ans.insert(ans.end(), all(p2));
            ans.insert(ans.end(), all(p3));
            return true;
          }
          cover[x] = id;
        }
      }
    }
    return false;
  };

  for (int i = 0; i < n; ++i)
    if (tin[i] == -1 && dfs(dfs, i)) return ans;
  return {};
}

// Unweighted girth in O(V(V + E)); returns -1 if acyclic.
inline int shortest_cycle(const vvi& adj) {
  int n = static_cast<int>(adj.size());
  int ans = n + 1;
  vi seen(n, -1);
  for (int u = 0; u < n; ++u) {
    for (int v : adj[u]) {
      if (u == v) return 1;
      if (seen[v] == u) ans = min(ans, 2);
      seen[v] = u;
    }
  }
  if (ans <= 2) return ans;
  vi dist(n), par(n);
  for (int s = 0; s < n; ++s) {
    fill(all(dist), -1);
    fill(all(par), -1);
    dist[s] = 0;
    vi q{s};
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      if (2 * dist[u] + 1 >= ans) break;
      for (int v : adj[u]) {
        if (dist[v] == -1) {
          dist[v] = dist[u] + 1;
          par[v] = u;
          q.push_back(v);
        } else if (v != par[u]) {
          ans = min(ans, dist[u] + dist[v] + 1);
        }
      }
    }
  }
  return ans > n ? -1 : ans;
}
