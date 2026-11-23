// Returns {edge_length, endpoint_u, endpoint_v, path}.
inline tuple<int, int, int, vi> tree_diameter(const vvi& adj) {
  int n = static_cast<int>(adj.size());
  if (n == 0) return {0, -1, -1, {}};
  auto bfs = [&](int src) -> pair<int, vi> {
    vi dist(n, -1), par(n, -1);
    dist[src] = 0;
    vi q{src};
    int far = src;
    for (size_t head = 0; head < q.size(); ++head) {
      int u = q[head];
      if (dist[u] > dist[far]) far = u;
      for (int v : adj[u]) {
        if (dist[v] == -1) {
          dist[v] = dist[u] + 1;
          par[v] = u;
          q.push_back(v);
        }
      }
    }
    return {far, par};
  };
  int u = bfs(0).first;
  auto [v, par] = bfs(u);
  vi path;
  for (int x = v; x != -1; x = par[x]) path.push_back(x);
  reverse(all(path));
  return {static_cast<int>(path.size()) - 1, u, v, path};
}

inline vi tree_centers(const vvi& adj) {
  auto [len, u, v, path] = tree_diameter(adj);
  if (path.empty()) return {};
  int m = static_cast<int>(path.size());
  if (m & 1) return {path[m / 2]};
  return {path[m / 2 - 1], path[m / 2]};
}

// Prefix/suffix rerooting DP (no inverse needed).
// merge(a, b) combines child contributions; add_edge(dp_u, u, p) lifts u -> p.
template <class T, class Merge, class AddEdge>
vector<T> reroot_dp(const vvi& adj, T id, Merge&& merge, AddEdge&& add_edge) {
  int n = static_cast<int>(adj.size());
  if (n == 0) return {};
  vector<T> down(n, id), ans(n, id);
  auto dfs1 = [&](auto& self, int u, int p) -> void {
    down[u] = id;
    for (int v : adj[u]) {
      if (v == p) continue;
      self(self, v, u);
      down[u] = merge(down[u], add_edge(down[v], v, u));
    }
  };
  dfs1(dfs1, 0, -1);

  auto dfs2 = [&](auto& self, int u, int p, const T& from_par) -> void {
    int k = static_cast<int>(adj[u].size());
    vector<T> pref(k + 1, id), suff(k + 1, id);
    for (int i = 0; i < k; ++i) {
      int v = adj[u][i];
      T c = (v == p) ? from_par : add_edge(down[v], v, u);
      pref[i + 1] = merge(pref[i], c);
    }
    ans[u] = pref[k];
    for (int i = k - 1; i >= 0; --i) {
      int v = adj[u][i];
      T c = (v == p) ? from_par : add_edge(down[v], v, u);
      suff[i] = merge(c, suff[i + 1]);
    }
    for (int i = 0; i < k; ++i) {
      int v = adj[u][i];
      if (v == p) continue;
      T without_v = merge(pref[i], suff[i + 1]);
      self(self, v, u, add_edge(without_v, u, v));
    }
  };
  dfs2(dfs2, 0, -1, id);
  return ans;
}

struct TreeIso {
  map<vi, int> mp;

  int rooted_id(const vvi& adj, int root) {
    auto dfs = [&](auto& self, int u, int p) -> int {
      vi ch;
      for (int v : adj[u])
        if (v != p) ch.push_back(self(self, v, u));
      sort(all(ch));
      auto [it, ins] = mp.emplace(ch, static_cast<int>(mp.size()));
      return it->second;
    };
    return dfs(dfs, root, -1);
  }

  ai2 unrooted_id(const vvi& adj) {
    vi cs = tree_centers(adj);
    if (cs.empty()) return {-1, -1};
    if (cs.size() == 1) return {rooted_id(adj, cs[0]), -1};
    int a = rooted_id(adj, cs[0]), b = rooted_id(adj, cs[1]);
    if (a > b) swap(a, b);
    return {a, b};
  }
};
