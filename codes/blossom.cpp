struct Blossom {
  int n = 0;
  vvi adj;
  vi match, p, base;
  vector<bool> used, blossom;

  explicit Blossom(int n = 0)
      : n(n), adj(n), match(n, -1), p(n), base(n), used(n), blossom(n) {}

  void add_edge(int u, int v) {
    if (u == v) return;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  int lca(int a, int b) {
    vector<bool> vis(n, false);
    while (true) {
      a = base[a];
      vis[a] = true;
      if (match[a] == -1) break;
      a = p[match[a]];
    }
    while (true) {
      b = base[b];
      if (vis[b]) return b;
      b = p[match[b]];
    }
  }

  void mark_path(int v, int b, int children) {
    while (base[v] != b) {
      blossom[base[v]] = blossom[base[match[v]]] = true;
      p[v] = children;
      children = match[v];
      v = p[match[v]];
    }
  }

  int find_path(int root) {
    fill(all(used), false);
    fill(all(p), -1);
    iota(all(base), 0);
    used[root] = true;
    vi q{root};
    for (size_t head = 0; head < q.size(); ++head) {
      int v = q[head];
      for (int to : adj[v]) {
        if (base[v] == base[to] || match[v] == to) continue;
        if (to == root || (match[to] != -1 && p[match[to]] != -1)) {
          int curbase = lca(v, to);
          fill(all(blossom), false);
          mark_path(v, curbase, to);
          mark_path(to, curbase, v);
          for (int i = 0; i < n; ++i) {
            if (blossom[base[i]]) {
              base[i] = curbase;
              if (!used[i]) {
                used[i] = true;
                q.push_back(i);
              }
            }
          }
        } else if (p[to] == -1) {
          p[to] = v;
          if (match[to] == -1) return to;
          to = match[to];
          used[to] = true;
          q.push_back(to);
        }
      }
    }
    return -1;
  }

  int max_matching() {
    int ans = 0;
    for (int u = 0; u < n; ++u) {
      if (match[u] != -1) continue;
      for (int v : adj[u]) {
        if (match[v] == -1) {
          match[u] = v;
          match[v] = u;
          ++ans;
          break;
        }
      }
    }
    for (int i = 0; i < n; ++i) {
      if (match[i] != -1) continue;
      int v = find_path(i);
      if (v != -1) {
        ++ans;
        while (v != -1) {
          int pv = p[v], ppv = match[pv];
          match[v] = pv;
          match[pv] = v;
          v = ppv;
        }
      }
    }
    return ans;
  }
};
