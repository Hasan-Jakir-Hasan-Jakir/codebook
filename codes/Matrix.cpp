using vi = vector<int>;
using vvi = vector<vi>;
int modPow(i64 b, i64 e);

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

i64 matDet(vvi v) { // v: non-empty, square
  int n = size(v);
  for (auto &w : v)
    for (int &i : w)
      if ((i %= MOD) < 0) i += MOD;
  i64 ans = 1;
  for (int i = 0; i < n; ++i) {
    int j = i;
    while (j < n && v[j][i] == 0) ++j;
    if (j == n) return 0;
    if (j != i) {
      swap(v[i], v[j]);
      ans = MOD - ans; }
    ans = ans * v[i][i] % MOD;
    i64 inv = modPow(v[i][i], MOD - 2);
    for (int r = i + 1; r < n; ++r) {
      if (v[r][i] == 0) continue;
      i64 f = v[r][i] * inv % MOD;
      for (int c = i + 1; c < n; ++c) {
        v[r][c] = (v[r][c] - f * v[i][c]) % MOD;
        if (v[r][c] < 0) v[r][c] += MOD; }}}
  return ans; }

vvi matInv(vvi v) { // v: non-empty, square
  int n = size(v);
  vvi ans(n, vi(n, 0));
  for (int i = 0; i < n; ++i) ans[i][i] = 1;
  for (auto &w : v)
    for (int &i : w)
      if ((i %= MOD) < 0) i += MOD;
  for (int i = 0; i < n; ++i) {
    int j = i;
    while (j < n && v[j][i] == 0) ++j;
    if (j == n) return {};
    swap(v[i], v[j]);
    swap(ans[i], ans[j]);
    i64 inv = modPow(v[i][i], MOD - 2);
    for (int c = 0; c < n; ++c) {
      v[i][c] = v[i][c] * inv % MOD;
      ans[i][c] = ans[i][c] * inv % MOD; }
    for (int r = 0; r < n; ++r) {
      if (v[r][i] == 0 || r == i) continue;
      i64 f = v[r][i];
      v[r][i] = 0;
      for (int c = i + 1; c < n; ++c)
        v[r][c] = (v[r][c] - f * v[i][c]) % MOD;
      for (int c = 0; c < n; ++c)
        ans[r][c] = (ans[r][c] - f * ans[i][c]) % MOD;
    }}
  for (auto &w : ans)
    for (int &i : w)
      if ((i %= MOD) < 0) i += MOD;
  return ans; }

vi matMulVec(vvi const &m, vi const &v) {
  int n = size(m), k = size(v);
  vi ans(n, 0);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < k; ++j)
      ans[i] = (ans[i] + 1LL * m[i][j] * v[j]) % MOD;
    if (ans[i] < 0) ans[i] += MOD; }
  return ans; }

vi solveLinear(vvi const &D, vi const &con) {
  vvi inv = matInv(D);
  return inv.empty() ? vi{} : matMulVec(inv, con); }
