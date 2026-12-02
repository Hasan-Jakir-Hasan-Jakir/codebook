// Rollback DSU (union by sz, no path comp).
// 0-indexed [0, n); O(log n) ops, O(1) undo.
// Space: O(n + merges) for history stack.
struct RollbackDSU {
  vi par, sz;
  int comps = 0;
  vpii hist;

  RollbackDSU(int n = 0) {init(n);}

  void init(int n) {
    par.resize(n);
    iota(all(par), 0);
    sz.assign(n, 1);
    comps = n;
    hist.clear();}

  int find(int x)const {
    while (par[x] != x)x = par[x];
    return x;}

  bool unite(int a, int b) {
    a = find(a), b = find(b);
    if (a == b)return 0;
    if (sz[a]<sz[b])swap(a, b);
    hist.push_back({a, b});
    par[b] = a, sz[a] += sz[b], --comps;
    return 1;}

  int snap()const {return sz(hist);}

  void rollback(int snapSz) {
    while (sz(hist)>snapSz) {
      auto[a, b] = hist.back();
      hist.pop_back();
      par[b] = b, sz[a] -= sz[b], ++comps;}}

  bool same(int a, int b)const {return find(a) == find(b);}

  int size(int x)const {return sz[find(x)];}};
