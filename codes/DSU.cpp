// Disjoint Set Union (path comp + union by sz).
// 0-indexed [0, n); O(alpha(n)), O(n) space.
struct DSU {
  vi par, sz;
  int comps = 0;

  DSU(int n = 0) {init(n);}

  void init(int n) {
    par.resize(n);
    iota(all(par), 0);
    sz.assign(n, 1);
    comps = n;}

  int find(int x) {return par[x] == x?x:par[x] = find(par[x]);}

  bool unite(int a, int b) {
    a = find(a), b = find(b);
    if (a == b)return 0;
    if (sz[a]<sz[b])swap(a, b);
    par[b] = a, sz[a] += sz[b], --comps;
    return 1;}

  bool same(int a, int b) {return find(a) == find(b);}

  int size(int x) {return sz[find(x)];}};
