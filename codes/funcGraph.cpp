// Functional graph (out-deg 1, 0-indexed).
// Build O(N log maxK), jump O(log k).
// Tail: cycId=-1; edge wt: track sum like up.
struct FuncGraph {
  int n = 0, lg = 0;
  vi nxt, cycId, cycPos, dist, root;
  vvi cycles, up;

  FuncGraph() {}

  FuncGraph(const vi & to, ll maxK = 1LL<<30) {
    build(to, maxK);}

  void build(const vi & to, ll maxK = 1LL<<30) {
    nxt = to, n = sz(nxt);
    vi inDeg(n, 0), que;
    for (int u = 0; u<n; ++u)++inDeg[nxt[u]];
    for (int u = 0; u<n; ++u)if (!inDeg[u])que.push_back(u);
    for (int i = 0; i<sz(que); ++i)
      if (!--inDeg[nxt[que[i]]])que.push_back(nxt[que[i]]);
    cycId = cycPos = root = vi(n, - 1);
    dist.assign(n, 0);
    cycles.clear();
    for (int u = 0; u<n; ++u)
      if (inDeg[u] && cycId[u] == - 1) {
        int id = sz(cycles);
        vi cyc;
        for (int v = u; cycId[v] == - 1; v = nxt[v])
          cycId[v] = id, cycPos[v] = sz(cyc), root[v] = v,
            cyc.push_back(v);
        cycles.push_back(move(cyc));}
    for (int i = sz(que) - 1; i >= 0; --i) {
      int u = que[i];
      dist[u] = dist[nxt[u]] + 1;
      root[u] = root[nxt[u]];}
    lg = 64 - __builtin_clzll(max(1LL, maxK));
    up.assign(lg, nxt);
    for (int k = 1; k<lg; ++k)
      for (int u = 0; u<n; ++u)
        up[k][u] = up[k - 1][up[k - 1][u]];}

  int jump(int u, ll k)const {
    for (int bit = 0; k>0 && bit<lg; ++bit, k >>= 1)
      if (k & 1)u = up[bit][u];
    return u;}};
