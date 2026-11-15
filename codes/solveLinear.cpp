// Solve D * x = con mod MOD (0-idx, ret {} if sing)
// TS:n^3, n^2; req: MOD prime, D n*n, sz(con) == n
using vi = vector<int>;
using vvi = vector<vi>;
vvi matInv(vvi v);

vi matMulVec(vvi const &m, vi const &v) {
  int n = size(m), k = size(v);
  vi ans(n, 0);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < k; ++j)
      ans[i] = (ans[i] + 1LL * m[i][j] * v[j]) % MOD;
    if (ans[i] < 0) ans[i] += MOD; }
  return ans; }

// Solve D * x = con mod MOD, returns {} if singular
// TS:n^3, n^2; req: MOD prime, D n*n, sz(con) == n
vi solveLinear(vvi const &D, vi const &con) {
  vvi inv = matInv(D);
  return inv.empty() ? vi{} : matMulVec(inv, con); }
