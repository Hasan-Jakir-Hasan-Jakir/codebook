// Requires: tarjanSCC.cpp
struct TwoSAT {
  int n = 0;
  vvi adj;

  explicit TwoSAT(int n = 0) : n(n), adj(2 * n) {}

  static int lit(int x, bool val) { return 2 * x + (val ? 1 : 0); }

  void add_imp(int a, int b) { adj[a].push_back(b); }

  void add_or(int x, bool vx, int y, bool vy) {
    int a = lit(x, vx), b = lit(y, vy);
    adj[a ^ 1].push_back(b);
    adj[b ^ 1].push_back(a);
  }

  void set_val(int x, bool val) {
    int a = lit(x, val);
    adj[a ^ 1].push_back(a);
  }

  void add_xor(int x, int y, bool val = true) {
    if (val) {
      add_or(x, true, y, true);
      add_or(x, false, y, false);
    } else {
      add_or(x, true, y, false);
      add_or(x, false, y, true);
    }
  }

  pair<bool, vi> solve() const {
    TarjanSCC scc(adj);
    vi ans(n);
    for (int i = 0; i < n; ++i) {
      if (scc.comp[2 * i] == scc.comp[2 * i + 1]) return {false, {}};
      ans[i] = scc.comp[2 * i + 1] > scc.comp[2 * i];
    }
    return {true, ans};
  }
};
