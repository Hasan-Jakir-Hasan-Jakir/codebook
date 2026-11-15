// Compute x * y mod MOD (0-idx, normalizes negative)
// TS:n*m*p, n*p; req: MOD>=1, x n*m, y m*p, n,m,p>=1
using vi = vector<int>;
using vvi = vector<vi>;

vvi matMul(vvi const &x, vvi const &y) {
  int n = size(x), m = size(y), p = size(y[0]);
  vvi ans(n, vi(p, 0));
  for (int i = 0; i < n; ++i)
    for (int k = 0; k < m; ++k)
      for (int j = 0; j < p; ++j)
        ans[i][j] = (ans[i][j]
          + 1LL * x[i][k] * y[k][j]) % MOD;
  for (auto &v : ans)
    for (int &i : v)
      if (i < 0) i += MOD;
  return ans; }
