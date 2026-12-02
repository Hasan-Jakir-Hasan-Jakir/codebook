// Heavy-Light Decomposition (0-indexed tree).
// O(N) build, O(log N) sub, O(log^2 N) path.
// Edges: store on child, skip lca in qryPath.
struct HLD {
  int n = 0;
  vi par, dep, heavy, head, pos, sub;
  Seg seg;

  HLD() {}

  HLD(const vvi & adj, const vll & vals = {}, int root = 0) {
    build(adj, vals, root);}

  void build(const vvi & adj, const vll & vals = {},
    int root = 0) {
    n = sz(adj);
    par = heavy = vi(n, - 1);
    dep = head = pos = sub = vi(n, 0);
    auto dfs1 = [ & ](auto & self, int u, int p)->int {
      par[u] = p, sub[u] = 1;
      int maxS = 0;
      for (int v:adj[u])
        if (v != p) {
          dep[v] = dep[u] + 1;
          int s = self(self, v, u);
          sub[u] += s;
          if (s>maxS)maxS = s, heavy[u] = v;}
      return sub[u];};
    dfs1(dfs1, root, - 1);
    int timer = 0;
    auto dfs2 = [ & ](auto & self, int u, int top)->void {
      head[u] = top, pos[u] = timer++;
      if (heavy[u] != - 1)self(self, heavy[u], top);
      for (int v:adj[u])
        if (v != par[u] && v != heavy[u])self(self, v, v);};
    dfs2(dfs2, root, root);
    vll base(n, Seg::ID);
    for (int i = 0; i<sz(vals); ++i)base[pos[i]] = vals[i];
    seg = Seg(base);}

  void upd(int u, ll x) {seg.upd(pos[u], x);}

  int lca(int u, int v)const {
    while (head[u] != head[v]) {
      if (dep[head[u]]<dep[head[v]])swap(u, v);
      u = par[head[u]];}
    return dep[u]<dep[v]?u:v;}

  ll qryPath(int u, int v)const {
    ll res = Seg::ID;
    while (head[u] != head[v]) {
      if (dep[head[u]]<dep[head[v]])swap(u, v);
      res = Seg::merge(res, seg.qry(pos[head[u]], pos[u] + 1));
      u = par[head[u]];}
    if (dep[u]>dep[v])swap(u, v);
    return Seg::merge(res, seg.qry(pos[u], pos[v] + 1));}

  ll qrySub(int u)const {
    return seg.qry(pos[u], pos[u] + sub[u]);}};
