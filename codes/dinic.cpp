// Dinic max flow, 0-indexed directed graph.
// O(V^2 E), O(E sqrt V) unit cap; O(V+E) mem.
struct Dinic {
  struct Edge {int to, rev; ll cap;};
  int n = 0;
  vector<vector<Edge>>adj;
  vi lvl, ptr;
  vpii edgePos;

  Dinic(int n = 0):n(n), adj(n), lvl(n), ptr(n) {}
  // Directed u->v with cap c; returns adj idx.

  int add(int u, int v, ll c) {
    int idx = sz(adj[u]);
    adj[u].push_back({v, sz(adj[v]), c});
    adj[v].push_back({u, idx, 0});
    edgePos.push_back({u, idx});
    return idx;}

  bool bfs(int s, int t) {
    fill(all(lvl), - 1), lvl[s] = 0;
    vi q{s};
    for (int h = 0; h<sz(q); ++h) {
      int u = q[h];
      for (auto & e:adj[u])
        if (e.cap>0 && lvl[e.to]<0)
          lvl[e.to] = lvl[u] + 1, q.push_back(e.to);}
    return lvl[t] != - 1;}
  // ptr[u] skips saturated/dead edges.

  ll dfs(int u, int t, ll f) {
    if (!f || u == t)return f;
    for (int & i = ptr[u]; i<sz(adj[u]); ++i) {
      auto & e = adj[u][i];
      if (!e.cap || lvl[e.to] != lvl[u] + 1)continue;
      if (ll pushed = dfs(e.to, t, min(f, e.cap))) {
        e.cap -= pushed;
        adj[e.to][e.rev].cap += pushed;
        return pushed;}}
    return 0;}

  ll flow(int s, int t) {
    ll ans = 0;
    while (bfs(s, t)) {
      fill(all(ptr), 0);
      while (ll pushed = dfs(s, t, INF))ans += pushed;}
    return ans;}
  // Call after flow; true if on s-side of cut.

  vector<bool>cutSide(int s)const {
    vector<bool>vis(n, 0);
    vi q{s};
    vis[s] = 1;
    for (int h = 0; h<sz(q); ++h)
      for (auto & e:adj[q[h]])
        if (e.cap>0 && !vis[e.to])
          vis[e.to] = 1, q.push_back(e.to);
    return vis;}

  vpii cutEdges(int s)const {
    auto vis = cutSide(s);
    vpii cut;
    for (auto[u, i]:edgePos)
      if (vis[u] && !vis[adj[u][i].to])
        cut.push_back({u, adj[u][i].to});
    return cut;}};
