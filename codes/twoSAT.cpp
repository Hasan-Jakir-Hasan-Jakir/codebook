// 2-SAT solver (0-indexed vars 0..n-1).
// Lit: 2*x + val (false=2*x, true=2*x+1).
// O(N + M) time/space via SCC.
struct TwoSAT {
  int n = 0;
  vvi adj;

  TwoSAT(int n = 0):n(n), adj(2 * n) {}

  static int lit(int x, bool val) {return 2 * x + val;}

  void addImp(int u, int v) {adj[u].push_back(v);}

  void addOr(int x, bool valX, int y, bool valY) {
    int litX = lit(x, valX), litY = lit(y, valY);
    addImp(litX ^ 1, litY), addImp(litY ^ 1, litX);}

  void setVal(int x, bool val) {
    int litX = lit(x, val);
    addImp(litX ^ 1, litX);}

  void addXor(int x, int y, bool val = 1) {
    addOr(x, 1, y, val), addOr(x, 0, y, !val);}
  // Returns {ok, ans}; picks later SCC.

  pair<bool, vi>solve()const {
    SCC scc(adj);
    vi ans(n);
    for (int i = 0; i<n; ++i) {
      if (scc.comp[2 * i] == scc.comp[2 * i + 1])return{0, {}};
      ans[i] = scc.comp[2 * i + 1]>scc.comp[2 * i];}
    return{1, ans};}};
