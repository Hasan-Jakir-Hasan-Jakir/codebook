// Lower-upper flow & max-weight closure; 0-idx.
// 1-2 MaxFlow calls on n+2 nodes.
struct LRFlow {
  int n;
  Dinic flow;
  vll bal;
  bool bad = 0;

  LRFlow(int n = 0):n(n), flow(n + 2), bal(n) {}

  void add(int u, int v, ll lo, ll hi) {
    if (lo>hi) {
      bad = 1;
      return;}
    bal[u] -= lo, bal[v] += lo;
    if (hi>lo)flow.add(u, v, hi - lo);}
  // Circulation check; mutates flow (one-shot).

  bool feasible() {
    if (bad)return 0;
    ll posSum = 0;
    for (int i = 0; i<n; ++i)
      if (bal[i]>0)posSum += bal[i], flow.add(n, i, bal[i]);
      else if (bal[i]<0)flow.add(i, n + 1, - bal[i]);
    return flow.flow(n, n + 1) == posSum;}

  ll prep(int s, int t) {
    int idx = flow.add(t, s, INF);
    if (!feasible())return - 1;
    int rev = flow.adj[t][idx].rev;
    ll base = flow.adj[s][rev].cap;
    flow.adj[t][idx].cap = 0;
    flow.adj[s][rev].cap = 0;
    return base;}
  // Bounded s->t max/min flow (-1 if bad).

  ll maxFlow(int s, int t) {
    ll base = prep(s, t);
    return base<0? - 1:base + flow.flow(s, t);}

  ll minFlow(int s, int t) {
    ll base = prep(s, t);
    return base<0? - 1:base - flow.flow(t, s);}};
// Max-weight closure (project selection).
// deps {u,v}: u needs v; returns {val,ids}.

pair<ll, vi>maxClosure(const vll & wt, const vpii & deps) {
  int n = sz(wt), src = n, snk = n + 1;
  Dinic flow(n + 2);
  ll posSum = 0;
  for (int i = 0; i<n; ++i)
    if (wt[i]>0)posSum += wt[i], flow.add(src, i, wt[i]);
    else if (wt[i]<0)flow.add(i, snk, - wt[i]);
  for (auto[u, v]:deps)flow.add(u, v, INF);
  ll ans = posSum - flow.flow(src, snk);
  auto side = flow.cutSide(src);
  vi ids;
  for (int i = 0; i<n; ++i)if (side[i])ids.push_back(i);
  return{ans, ids};}
