inline bool nim_win(const v64& piles) {
  i64 x = 0;
  for (i64 p : piles) x ^= p;
  return x != 0;
}

inline bool misere_nim_win(const v64& piles) {
  bool all_one = true;
  i64 x = 0;
  for (i64 p : piles) {
    if (p > 1) all_one = false;
    x ^= p;
  }
  return all_one ? (x == 0) : (x != 0);
}

// 0-indexed staircase Nim: moves shift stones from i to i - 1 (0 is sink).
inline bool staircase_nim_win(const v64& piles) {
  i64 x = 0;
  for (size_t i = 1; i < piles.size(); i += 2) x ^= piles[i];
  return x != 0;
}

inline int mex(const vi& vals) {
  int n = static_cast<int>(vals.size());
  vector<bool> seen(n + 1, false);
  for (int v : vals)
    if (v >= 0 && v <= n) seen[v] = true;
  int m = 0;
  while (seen[m]) ++m;
  return m;
}

inline vi grundy_dag(const vvi& adj) {
  int n = static_cast<int>(adj.size());
  vi g(n, -1);
  auto dfs = [&](auto& self, int u) -> int {
    if (g[u] != -1) return g[u];
    vi ch;
    ch.reserve(adj[u].size());
    for (int v : adj[u]) ch.push_back(self(self, v));
    return g[u] = mex(ch);
  };
  for (int i = 0; i < n; ++i)
    if (g[i] == -1) dfs(dfs, i);
  return g;
}

// Colon Principle: Grundy value of Green Hackenbush on a rooted tree.
inline int green_hackenbush_tree(const vvi& adj, int root = 0) {
  auto dfs = [&](auto& self, int u, int p) -> int {
    int g = 0;
    for (int v : adj[u])
      if (v != p) g ^= (self(self, v, u) + 1);
    return g;
  };
  return dfs(dfs, root, -1);
}
