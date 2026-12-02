// Edmonds' Blossom general graph matching.
// 0-indexed undirected; match[u]=-1 if free.
// O(V^3) time, O(V + E) space.
struct Blossom {
  int n;
  vvi adj;
  vi match, par, base, used, inBlos;

  Blossom(int n = 0):n(n), adj(n), match(n, - 1), par(n),
    base(n), used(n), inBlos(n) {}

  void add(int u, int v) {
    if (u != v)adj[u].push_back(v), adj[v].push_back(u);}
  // LCA of a, b in alternating BFS tree.

  int lca(int a, int b) {
    vi vis(n);
    for (;; a = par[match[a]]) {
      a = base[a], vis[a] = 1;
      if (match[a]<0)break;}
    for (;; b = par[match[b]]) {
      b = base[b];
      if (vis[b])return b;}}
  // Contracts blossom to blosBase, flips links.

  void mark(int v, int blosBase, int child) {
    while (base[v] != blosBase) {
      inBlos[base[v]] = inBlos[base[match[v]]] = 1;
      par[v] = child, child = match[v];
      v = par[match[v]];}}

  int bfs(int root) {
    fill(all(used), 0), fill(all(par), - 1);
    iota(all(base), 0);
    used[root] = 1;
    vi que{root};
    for (int head = 0; head<sz(que); ++head) {
      int v = que[head];
      for (int to:adj[v]) {
        if (base[v] == base[to] || match[v] == to)continue;
        if (to == root ||
          (match[to] >= 0 && par[match[to]] >= 0)) {
          int blosBase = lca(v, to);
          fill(all(inBlos), 0);
          mark(v, blosBase, to);
          mark(to, blosBase, v);
          for (int i = 0; i<n; ++i)
            if (inBlos[base[i]]) {
              base[i] = blosBase;
              if (!used[i])used[i] = 1, que.push_back(i);}
        }else if (par[to]<0) {
          par[to] = v;
          if (match[to]<0)return to;
          to = match[to], used[to] = 1;
          que.push_back(to);}}}
    return - 1;}

  int maxMatch() {
    int ans = 0;
    for (int u = 0; u<n; ++u)
      if (match[u]<0)
        for (int v:adj[u])
          if (match[v]<0) {
            match[u] = v, match[v] = u, ++ans;
            break;}
    for (int i = 0; i<n; ++i)
      if (match[i]<0)
        if (int v = bfs(i);v >= 0) {
          ++ans;
          while (v >= 0) {
            int parV = par[v], nxtV = match[parV];
            match[v] = parV, match[parV] = v;
            v = nxtV;}}
    return ans;}};
