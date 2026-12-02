// DSU on tree: distinct colors per subtree.
// O(n log n) time, O(n + maxCol) space.
// 0-indexed tree; col[u] >= 0, default root 0.
struct Sack {
  int n = 0, root = 0, timer = 0, distinct = 0;
  vvi adj;
  vi col, cnt, sub, heavy, tin, tout, ord;

  Sack(const vvi & adjIn, const vi & colIn,
    int rootIn = 0):n(sz(adjIn)), root(rootIn), adj(adjIn),
    col(colIn) {
    int mx = - 1;
    if (!col.empty())mx = * max_element(all(col));
    cnt.assign(mx + 1, 0);
    heavy = vi(n, - 1), sub = tin = tout = ord = vi(n, 0);
    if (n)dfsSz(root, - 1);}

  void dfsSz(int u, int par) {
    tin[u] = timer, ord[timer++] = u, sub[u] = 1;
    int maxSub = 0;
    for (int v:adj[u])
      if (v != par) {
        dfsSz(v, u);
        sub[u] += sub[v];
        if (sub[v]>maxSub)maxSub = sub[v], heavy[u] = v;}
    tout[u] = timer;}

  void add(int u) {
    if (cnt[col[u]]++ == 0)++distinct;}

  void rem(int u) {
    if (--cnt[col[u]] == 0)--distinct;}

  void dfsRun(int u, int par, bool keep, vi & ans) {
    for (int v:adj[u])
      if (v != par && v != heavy[u])dfsRun(v, u, 0, ans);
    if (heavy[u] != - 1)dfsRun(heavy[u], u, 1, ans);
    for (int v:adj[u])
      if (v != par && v != heavy[u])
        for (int i = tin[v]; i<tout[v]; ++i)add(ord[i]);
    add(u);
    ans[u] = distinct;
    if (!keep)
      for (int i = tin[u]; i<tout[u]; ++i)rem(ord[i]);}

  vi solve() {
    vi ans(n, 0);
    if (n)dfsRun(root, - 1, 0, ans);
    return ans;}};
