// Hopcroft-Karp bipartite matching, 0-indexed.
// O(E sqrt V) time, O(V + E) space.
// matchL[u], matchR[v] = -1 if unmatched.
struct HopcroftKarp {
  int nL, nR;
  vvi adj;
  vi matchL, matchR, dist;

  HopcroftKarp(int nL = 0, int nR = 0):nL(nL), nR(nR), adj(nL),
    matchL(nL, - 1), matchR(nR, - 1), dist(nL) {}

  void add(int u, int v) {adj[u].push_back(v);}

  bool bfs() {
    vi que;
    for (int u = 0; u<nL; ++u)
      if (matchL[u]<0)dist[u] = 0, que.push_back(u);
      else dist[u] = - 1;
    bool found = 0;
    for (int head = 0; head<sz(que); ++head) {
      int u = que[head];
      for (int v:adj[u]) {
        int u2 = matchR[v];
        if (u2<0)found = 1;
        else if (dist[u2]<0)
          dist[u2] = dist[u] + 1, que.push_back(u2);}}
    return found;}

  bool dfs(int u) {
    for (int v:adj[u]) {
      int u2 = matchR[v];
      if (u2<0 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
        matchL[u] = v, matchR[v] = u;
        return 1;}}
    dist[u] = - 1;
    return 0;}

  int maxMatch() {
    int ans = 0;
    while (bfs())
      for (int u = 0; u<nL; ++u)
        if (matchL[u]<0 && dfs(u))++ans;
    return ans;}
  // Konig min vertex cover (after maxMatch).

  pair<vi, vi>minCover()const {
    vi visL(nL), visR(nR), que;
    for (int u = 0; u<nL; ++u)
      if (matchL[u]<0)visL[u] = 1, que.push_back(u);
    for (int head = 0; head<sz(que); ++head) {
      int u = que[head];
      for (int v:adj[u])
        if (!visR[v] && matchL[u] != v) {
          visR[v] = 1;
          int u2 = matchR[v];
          if (u2 >= 0 && !visL[u2])
            visL[u2] = 1, que.push_back(u2);}}
    vi covL, covR;
    for (int u = 0; u<nL; ++u)if (!visL[u])covL.push_back(u);
    for (int v = 0; v<nR; ++v)if (visR[v])covR.push_back(v);
    return{covL, covR};}
  // Max independent set (after maxMatch).

  pair<vi, vi>maxIndep()const {
    auto[covL, covR] = minCover();
    vi inL(nL, 1), inR(nR, 1), indL, indR;
    for (int u:covL)inL[u] = 0;
    for (int v:covR)inR[v] = 0;
    for (int u = 0; u<nL; ++u)if (inL[u])indL.push_back(u);
    for (int v = 0; v<nR; ++v)if (inR[v])indR.push_back(v);
    return{indL, indR};}};
