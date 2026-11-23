struct RollbackDSU {
  vi p;
  int comps = 0;
  vai3 hist;

  explicit RollbackDSU(int n = 0) { init(n); }

  void init(int n) {
    p.assign(n, -1);
    comps = n;
    hist.clear();
  }

  int find(int x) const {
    while (p[x] >= 0) x = p[x];
    return x;
  }

  bool unite(int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;
    if (p[a] > p[b]) swap(a, b);
    hist.push_back({a, b, p[b]});
    p[a] += p[b];
    p[b] = a;
    --comps;
    return true;
  }

  int snapshot() const { return static_cast<int>(hist.size()); }

  void rollback(int snap) {
    while (static_cast<int>(hist.size()) > snap) {
      auto [a, b, pb] = hist.back();
      hist.pop_back();
      p[a] -= pb;
      p[b] = pb;
      ++comps;
    }
  }

  bool same(int a, int b) const { return find(a) == find(b); }
  int size(int x) const { return -p[find(x)]; }
};
